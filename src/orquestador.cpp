// orquestador.cpp - scheduler del pick & place con el Lite 6 (Raspberry Pi 5, C++20).
//
//   Hilo 1  cámara frontal : foto -> ArUco -> visionProcess (MATLAB) -> ficha y 3 bases (px)
//                            -> AffineTrans -> coordenadas del robot (mm)
//   Hilo 2  visión estéreo : estereo_gmp() -> letra de la ficha: P, M o G
//   Hilo 3  robot          : robot/robot.py mueve el Lite 6 y avisa DEPOSITANDO / OK
//
//   Scheduler (main), una vuelta por ficha:
//     1. hilos 1 y 2 en paralelo  ->  2. espera los dos datos  ->  3. PICK al robot
//     4. DEPOSITANDO: el robot ya está sobre la base -> se relanzan los hilos 1 y 2
//     5. OK: ficha dejada y robot en HOME -> vuelve al paso 2 ... hasta que no haya fichas
//
// Uso: ./orquestador [--foto-frontal F] [--camara N] [--izq F --der F] [--python EXE]
//      (robot simulado con ROBOT_SIMULATION=1; ejecutar.sh lo pone por defecto)

#include <array>
#include <chrono>
#include <condition_variable>
#include <csignal>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <deque>
#include <future>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <string>
#include <thread>

#include <sys/wait.h>
#include <unistd.h>

#include "afin.hpp"
#include "calibracion.hpp"
#include "estereo.h"
#include "frontal.hpp"

using namespace std::chrono_literals;

#ifndef ROBOT_PY
#define ROBOT_PY "robot/robot.py"
#endif
#ifndef DIR_FOTOS
#define DIR_FOTOS "."
#endif

// ---------- Tipos de ficha: índice = orden de las bases en la visión frontal ----------
constexpr const char* kTipo[3] = {"BigC", "MediumC", "SmallC"};
constexpr const char* kNombre[3] = {"grande", "mediana", "pequeña"};

static int tipoDeLetra(char c) { return c == 'G' ? 0 : c == 'M' ? 1 : c == 'P' ? 2 : -1; }

// ---------- Consola: una línea por evento (el spinner se borra antes de escribir) ----------
static std::mutex g_consola;

static std::string fmt(const char* f, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, f);
    std::vsnprintf(buf, sizeof buf, f, ap);
    va_end(ap);
    return buf;
}

static void log(const char* quien, const std::string& msg) {
    std::lock_guard<std::mutex> lk(g_consola);
    std::printf("\r\033[K%-9s %s\n", quien, msg.c_str());
    std::fflush(stdout);
}

// ---------- Hilo 1: cámara frontal -> coordenadas del robot ----------
struct Frontal {
    std::optional<Point> ficha;                  // robot mm
    std::array<std::optional<Point>, 3> bases;   // robot mm (grande, mediana, pequeña)
};

static Frontal hilo1(CamaraFrontal& cam, const AffineTransform& T) {
    log("[hilo 1]", "script 1 (cámara frontal) ejecutándose: " + cam.fuente());
    const DeteccionFrontal d = cam.detectar();
    Frontal r;
    if (d.ficha) {
        r.ficha = T.transform(*d.ficha);
        log("[hilo 1]", fmt("ficha: (%.1f, %.1f) px -> robot X %.1f  Y %.1f mm (Z según su tipo)",
                            d.ficha->x, d.ficha->y, r.ficha->x, r.ficha->y));
    } else {
        log("[hilo 1]", fmt("no se ve ninguna ficha (%d marcadores)", d.marcadores));
    }
    log("[hilo 1]", "foto guardada: " DIR_FOTOS "/frontal.png y frontal_marcas.jpg");
    for (int k = 0; k < 3; ++k) {
        if (!d.bases[k]) continue;
        r.bases[k] = T.transform(*d.bases[k]);
        log("[hilo 1]", fmt("base %-7s: robot X %.1f  Y %.1f", kTipo[k], r.bases[k]->x, r.bases[k]->y));
    }
    log("[hilo 1]", "script 1 terminado");
    return r;
}

// ---------- Hilo 2: visión estéreo -> letras (la primera es la ficha a recoger) ----------
static std::string hilo2(const EstereoConfig& cfg) {
    log("[hilo 2]", "script 2 (visión estéreo) ejecutándose...");
    char tipos[ESTEREO_MAX_PIEZAS + 1];
    char error[256] = "";
    const int n = estereo_gmp(&cfg, tipos, error, sizeof error);
    if (n < 0) throw std::runtime_error(std::string("visión estéreo: ") + error);
    log("[hilo 2]", n ? fmt("script 2 terminado: pieza %c  (todas: %s)", tipos[0], tipos)
                      : std::string("script 2 terminado: no ve fichas"));
    return std::string(tipos, static_cast<size_t>(n));
}

// ---------- Hilo 3: robot.py (Python) por pipes; el lector junta sus eventos ----------
class Robot {
public:
    Robot(const std::string& python, const std::string& script) {
        int a[2], b[2];   // a: orquestador -> Python (stdin), b: Python -> orquestador (stdout)
        if (pipe(a) || pipe(b)) throw std::runtime_error("pipe");
        pid_ = fork();
        if (pid_ == 0) {
            dup2(a[0], 0);
            dup2(b[1], 1);
            close(a[0]); close(a[1]); close(b[0]); close(b[1]);
            execlp(python.c_str(), python.c_str(), "-u", script.c_str(), static_cast<char*>(nullptr));
            _exit(127);
        }
        close(a[0]);
        close(b[1]);
        in_ = a[1];
        out_ = b[0];
        signal(SIGPIPE, SIG_IGN);
        lector_ = std::thread([this] { leer(); });
    }

    ~Robot() {
        close(in_);   // Python termina al cerrarse su stdin
        lector_.join();
        waitpid(pid_, nullptr, 0);
    }

    void enviar(const std::string& linea) {
        const std::string s = linea + "\n";
        if (write(in_, s.data(), s.size()) != static_cast<ssize_t>(s.size()))
            throw std::runtime_error("robot.py ya no recibe órdenes");
    }

    // Espera un evento ("LISTO", "DEPOSITANDO", "OK", "FIN"); ERROR o cierre -> excepción.
    void esperar(const std::string& nombre, std::chrono::seconds max) {
        std::unique_lock<std::mutex> lk(m_);
        if (!cv_.wait_for(lk, max, [&] { return !eventos_.empty() || cerrado_; }))
            throw std::runtime_error("el robot no respondió " + nombre + " a tiempo");
        if (eventos_.empty()) throw std::runtime_error("robot.py se cerró");
        const std::string e = eventos_.front();
        eventos_.pop_front();
        if (e.rfind("ERROR", 0) == 0) throw std::runtime_error("robot: " + e);
        if (e != nombre) throw std::runtime_error("se esperaba " + nombre + " y llegó " + e);
    }

private:
    // Hilo 3: lee las líneas JSON de robot.py y guarda el evento (y el error, si lo hay).
    void leer() {
        std::string buf;
        char tmp[512];
        ssize_t n;
        while ((n = read(out_, tmp, sizeof tmp)) > 0) {
            buf.append(tmp, static_cast<size_t>(n));
            for (size_t nl; (nl = buf.find('\n')) != std::string::npos; buf.erase(0, nl + 1)) {
                std::string e = campo(buf.substr(0, nl), "evento");
                if (e == "ERROR") e += ": " + campo(buf.substr(0, nl), "error");
                if (e.empty()) continue;
                std::lock_guard<std::mutex> lk(m_);
                eventos_.push_back(e);
                cv_.notify_all();
            }
        }
        std::lock_guard<std::mutex> lk(m_);
        cerrado_ = true;
        cv_.notify_all();
    }

    static std::string campo(const std::string& json, const std::string& clave) {
        const size_t i = json.find("\"" + clave + "\"");
        if (i == std::string::npos) return {};
        const size_t a = json.find('"', json.find(':', i) + 1);
        const size_t b = json.find('"', a + 1);
        return (a == std::string::npos || b == std::string::npos) ? std::string() : json.substr(a + 1, b - a - 1);
    }

    pid_t pid_ = -1;
    int in_ = -1, out_ = -1;
    std::thread lector_;
    std::mutex m_;
    std::condition_variable cv_;
    std::deque<std::string> eventos_;
    bool cerrado_ = false;
};

// ---------- Scheduler ----------

// Espera a que terminen los hilos 1 y 2 mostrando un spinner.
template <class A, class B>
static void esperarDatos(A& f1, B& f2) {
    const char giro[] = "|/-\\";
    for (int i = 0; f1.wait_for(0s) != std::future_status::ready ||
                    f2.wait_for(0s) != std::future_status::ready; ++i) {
        {
            std::lock_guard<std::mutex> lk(g_consola);
            // "\r" al final: lo que escriba otro proceso empieza al inicio de la línea
            std::printf("\r\033[K%-9s esperando datos de los scripts 1 y 2 %c\r", "[sched]", giro[i % 4]);
            std::fflush(stdout);
        }
        std::this_thread::sleep_for(150ms);
    }
}

int main(int argc, char** argv) {
    std::string fotoFrontal, izq, der, python = "python3";
    int camara = 0;
    for (int i = 1; i + 1 < argc; i += 2) {
        const std::string a = argv[i], v = argv[i + 1];
        if (a == "--foto-frontal") fotoFrontal = v;
        else if (a == "--camara") camara = std::stoi(v);
        else if (a == "--izq") izq = v;
        else if (a == "--der") der = v;
        else if (a == "--python") python = v;
    }

    // Calibración (puntos cámara -> robot y alturas Z): calibracion.txt, ver calibrar.py.
    Calibracion cal;
    try {
        cal = leerCalibracion();
    } catch (const std::exception& e) {
        log("[sched]", std::string("ERROR: ") + e.what());
        return 2;
    }
    const AffineTransform& T = cal.T;
    log("[sched]", "calibración: " CALIBRACION);
    for (int k = 0; k < 3; ++k)
        log("[sched]", fmt("  %c: agarrar en Z %.1f  -> base %-7s Z %.1f", "GMP"[k], cal.zFicha[k],
                           kTipo[k], cal.zBase[k]));
    CamaraFrontal cam(fotoFrontal, camara);
    EstereoConfig cfg{};   // por defecto: servidor de cámaras http://10.42.0.1:8080
    if (!izq.empty()) cfg.foto_izq = izq.c_str();
    if (!der.empty()) cfg.foto_der = der.c_str();

    log("[sched]", "arrancando robot.py...");
    Robot robot(python, ROBOT_PY);
    std::array<std::optional<Point>, 3> bases;   // última posición vista de cada base
    int recogidas = 0, codigo = 0;

    try {
        robot.esperar("LISTO", 120s);
        log("[sched]", "robot en HOME y listo");

        // Paso 1: los scripts 1 y 2 en paralelo.
        auto f1 = std::async(std::launch::async, hilo1, std::ref(cam), std::cref(T));
        auto f2 = std::async(std::launch::async, hilo2, std::cref(cfg));

        for (;;) {
            // Paso 2: los dos datos.
            esperarDatos(f1, f2);
            const Frontal fr = f1.get();
            const std::string letras = f2.get();
            for (int k = 0; k < 3; ++k)
                if (fr.bases[k]) bases[k] = fr.bases[k];   // si el brazo tapa una base, se usa la última

            if (!fr.ficha && letras.empty()) {
                log("[sched]", "no quedan fichas");
                break;
            }
            if (!fr.ficha || letras.empty())
                throw std::runtime_error(fr.ficha ? "la cámara frontal ve una ficha pero el estéreo no"
                                                  : "el estéreo ve fichas pero la cámara frontal no");
            const int t = tipoDeLetra(letras[0]);
            if (t < 0) throw std::runtime_error(std::string("letra desconocida del estéreo: ") + letras[0]);
            if (!bases[t]) throw std::runtime_error(std::string("todavía no se ha visto la base ") + kTipo[t]);

            // Paso 3: mover el robot.
            const Point f = *fr.ficha, b = *bases[t];
            log("[sched]", fmt("ficha %d: %c (%s) en X %.1f  Y %.1f  Z %.1f  -> base %s en X %.1f  Y %.1f  Z %.1f",
                               recogidas + 1, letras[0], kNombre[t], f.x, f.y, cal.zFicha[t], kTipo[t], b.x, b.y, cal.zBase[t]));
            robot.enviar(fmt("{\"cmd\":\"PICK\",\"ficha\":[%.2f,%.2f,%.2f],\"base\":[%.2f,%.2f,%.2f],\"tipo\":\"%s\"}",
                             f.x, f.y, cal.zFicha[t], b.x, b.y, cal.zBase[t], kTipo[t]));
            log("[hilo 3]", "script 3 (robot) ejecutándose: va por la ficha...");

            // Paso 4: sobre la base -> fotos nuevas mientras deposita.
            robot.esperar("DEPOSITANDO", 180s);
            log("[hilo 3]", "DEPOSITANDO: el robot ya está sobre la base -> se relanzan los scripts 1 y 2");
            f1 = std::async(std::launch::async, hilo1, std::ref(cam), std::cref(T));
            f2 = std::async(std::launch::async, hilo2, std::cref(cfg));

            // Paso 5: ficha dejada y robot en HOME.
            robot.esperar("OK", 180s);
            log("[hilo 3]", "ficha dejada en la base; robot en HOME");
            ++recogidas;
        }
        robot.enviar("{\"cmd\":\"SALIR\"}");
        robot.esperar("FIN", 90s);
    } catch (const std::exception& e) {
        log("[sched]", std::string("ERROR: ") + e.what() + " (el robot se detiene)");
        codigo = 1;
    }
    log("[sched]", fmt("terminado: %d ficha(s) recogida(s)", recogidas));
    return codigo;
}
