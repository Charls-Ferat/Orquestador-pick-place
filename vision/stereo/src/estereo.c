/* estereo.c - pide las fotos a Python, las procesa con estereoGMP y devuelve G/M/P.
 *
 * Ver estereo.h. Sólo usa POSIX (fork/exec, pipe, poll): Raspberry Pi OS y macOS.
 * La visión está toda en librerias/estereo/estereoGMP.c (generado; no editar).
 */
#define _POSIX_C_SOURCE 200809L

#include "estereo.h"

#include <errno.h>
#include <netdb.h>
#include <poll.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "estereoGMP.h"   /* generado: estereoGMP(), _initialize(), _terminate() */

/* Tamaño de las fotos con el que se generó estereoGMP.c: lo da CMake (-DESTEREO_ANCHO/ALTO)
 * o, en el paquete estereo_gmp, estereo_tamano.h. */
#if !defined(ESTEREO_ANCHO) || !defined(ESTEREO_ALTO)
#include "estereo_tamano.h"
#endif
#if !defined(ESTEREO_ANCHO) || !defined(ESTEREO_ALTO)
#error "Falta el tamaño de las fotos (ESTEREO_ANCHO / ESTEREO_ALTO)"
#endif

/* Carpeta del paquete: si cfg->script es NULL se usa ESTEREO_DIR/python/pedir_imagenes.py */
#ifdef ESTEREO_DIR
#define SCRIPT_POR_DEFECTO ESTEREO_DIR "/python/pedir_imagenes.py"
#endif

/* bytes de UNA foto RGB888 */
#define BYTES_FOTO ((size_t)ESTEREO_ANCHO * (size_t)ESTEREO_ALTO * 3u)

#define SERVIDOR_POR_DEFECTO "http://10.42.0.1:8080"

/* Si el servidor cierra la conexión, send() debe dar error, no matar el programa. */
#ifdef MSG_NOSIGNAL
#define SIN_SIGPIPE MSG_NOSIGNAL
#else
#define SIN_SIGPIPE 0
#endif

int estereo_ancho(void) { return ESTEREO_ANCHO; }
int estereo_alto(void) { return ESTEREO_ALTO; }

static void poner_error(char *error, size_t errlen, const char *fmt, ...) {
    if (error == NULL || errlen == 0) return;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(error, errlen, fmt, ap);
    va_end(ap);
}

static long long ahora_ms(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (long long)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

/* Lee exactamente n bytes de fd antes de `limite` (ms). 0 = bien, -1 = EOF/error, -2 = tiempo. */
static int leer_exacto(int fd, unsigned char *buf, size_t n, long long limite) {
    size_t hecho = 0;
    while (hecho < n) {
        long long resta = limite - ahora_ms();
        if (resta <= 0) return -2;
        struct pollfd p = {fd, POLLIN, 0};
        int r = poll(&p, 1, resta > 1000 ? 1000 : (int)resta);
        if (r < 0 && errno == EINTR) continue;
        if (r < 0) return -1;
        if (r == 0) continue;
        ssize_t k = read(fd, buf + hecho, n - hecho);
        if (k < 0 && errno == EINTR) continue;
        if (k <= 0) return -1;
        hecho += (size_t)k;
    }
    return 0;
}

/* Espera al hijo hasta `limite`; si no termina lo mata. Devuelve el status de waitpid. */
static int esperar_hijo(pid_t pid, long long limite, int *matado) {
    int status = 0;
    *matado = 0;
    for (;;) {
        pid_t r = waitpid(pid, &status, WNOHANG);
        if (r == pid) return status;
        if (r < 0 && errno != EINTR) return -1;
        if (ahora_ms() >= limite) {
            kill(pid, SIGKILL);
            waitpid(pid, &status, 0);
            *matado = 1;
            return status;
        }
        struct timespec dt = {0, 20 * 1000000L};
        nanosleep(&dt, NULL);
    }
}

/* MATLAB guarda las imágenes por columnas [H W 3]; Python manda fila por fila R,G,B. */
static void a_columnas(const unsigned char *rgb, unsigned char *mat) {
    const size_t H = ESTEREO_ALTO, W = ESTEREO_ANCHO;
    for (size_t r = 0; r < H; ++r)
        for (size_t c = 0; c < W; ++c)
            for (size_t ch = 0; ch < 3; ++ch)
                mat[r + H * c + H * W * ch] = rgb[(r * W + c) * 3 + ch];
}

/* ---- Resultado en JSON ---------------------------------------------------------- */
static void json_cajas(FILE *f, const double c[][4], int n) {
    fputc('[', f);
    for (int k = 0; k < n; ++k)   /* base 1 -> bordes de píxel con origen 0 */
        fprintf(f, "%s[%.1f,%.1f,%.1f,%.1f]", k ? "," : "", c[k][0] - 1, c[k][1] - 1, c[k][2],
                c[k][3]);
    fputc(']', f);
}

static void json_diag(FILE *f, const EstereoDetalle *d, int c, int n) {
    fprintf(f, "{\"detectadas\":%d,\"contornos\":%d,\"por_tamano\":%d,\"por_interior\":%d,"
               "\"por_fondo\":%d,\"por_relleno\":%d,\"ignorados\":%d}",
            n, d->contornos[c], d->por_tamano[c], d->por_interior[c], d->por_fondo[c],
            d->por_relleno[c], d->ignorados[c]);
}

static void json_perfil(FILE *f, const double *p) {
    fputc('[', f);
    for (int z = 0; z < ESTEREO_NZ; ++z) fprintf(f, "%s%.4f", z ? "," : "", p[z]);
    fputc(']', f);
}

char *estereo_json(const EstereoDetalle *d) {
    char *buf = NULL;
    size_t largo = 0;
    FILE *f = open_memstream(&buf, &largo);
    if (f == NULL) return NULL;
    fprintf(f, "{\"tipos\":\"%s\",\"ancho\":%d,\"alto\":%d,\"orden\":[", d->tipos,
            ESTEREO_ANCHO, ESTEREO_ALTO);
    for (int k = 0; k < d->n; ++k) fprintf(f, "%s%d", k ? "," : "", d->orden[k]);
    fputs("],\"medidas\":[", f);
    for (int k = 0; k < d->n; ++k) {
        fprintf(f, "%s{\"hd\":%.3f,\"rel\":%.3f,\"perfilIzq\":", k ? "," : "", d->hd[k],
                d->rel[k]);
        json_perfil(f, d->perfil_izq[k]);
        fputs(",\"perfilDer\":", f);
        json_perfil(f, d->perfil_der[k]);
        fputc('}', f);
    }
    fputs("],\"izq\":", f);
    json_cajas(f, d->caja_izq, d->n_izq);
    fputs(",\"der\":", f);
    json_cajas(f, d->caja_der, d->n_der);
    fputs(",\"diag\":{\"izq\":", f);
    json_diag(f, d, 0, d->n_izq);
    fputs(",\"der\":", f);
    json_diag(f, d, 1, d->n_der);
    fputs("}}\n", f);
    fclose(f);
    return buf;
}

/* POST /resultado al servidor de cámaras (http://HOST:PUERTO). Sólo avisa si falla. */
static void publicar(const char *url, const EstereoDetalle *d) {
    char host[128] = "", puerto[8] = "80";
    const char *h = strncmp(url, "http://", 7) == 0 ? url + 7 : url;
    size_t i = 0;
    while (h[i] && h[i] != ':' && h[i] != '/' && i + 1 < sizeof host) { host[i] = h[i]; ++i; }
    host[i] = '\0';
    if (h[i] == ':') {
        size_t j = 0;
        ++i;
        while (h[i] >= '0' && h[i] <= '9' && j + 1 < sizeof puerto) puerto[j++] = h[i++];
        puerto[j] = '\0';
    }
    char *cuerpo = estereo_json(d);
    if (cuerpo == NULL) return;

    struct addrinfo pista = {0}, *res = NULL;
    pista.ai_family = AF_UNSPEC;
    pista.ai_socktype = SOCK_STREAM;
    int s = -1;
    if (getaddrinfo(host, puerto, &pista, &res) == 0) {
        for (struct addrinfo *r = res; r != NULL && s < 0; r = r->ai_next) {
            s = socket(r->ai_family, r->ai_socktype, r->ai_protocol);
            if (s < 0) continue;
            struct timeval tv = {3, 0};
            setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
            setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv);
#ifdef SO_NOSIGPIPE
            int uno = 1;
            setsockopt(s, SOL_SOCKET, SO_NOSIGPIPE, &uno, sizeof uno);
#endif
            if (connect(s, r->ai_addr, r->ai_addrlen) != 0) { close(s); s = -1; }
        }
        freeaddrinfo(res);
    }
    if (s < 0) {
        fprintf(stderr, "[estereo] no se pudo publicar el resultado en %s\n", url);
        free(cuerpo);
        return;
    }
    char cab[256];
    size_t largo = strlen(cuerpo);
    int nc = snprintf(cab, sizeof cab,
                      "POST /resultado HTTP/1.0\r\nHost: %s\r\nContent-Type: application/json\r\n"
                      "Content-Length: %zu\r\nConnection: close\r\n\r\n", host, largo);
    int ok = send(s, cab, (size_t)nc, SIN_SIGPIPE) == nc;
    for (size_t off = 0; ok && off < largo;) {
        ssize_t w = send(s, cuerpo + off, largo - off, SIN_SIGPIPE);
        if (w <= 0) ok = 0; else off += (size_t)w;
    }
    char resp[64] = "";
    ssize_t r = ok ? read(s, resp, sizeof resp - 1) : -1;
    if (r > 0) resp[r] = '\0';
    close(s);
    free(cuerpo);
    if (r > 0 && strstr(resp, " 200 ") != NULL) {
        fprintf(stderr, "[estereo] resultado en la página: %s\n", url);
    } else if (r > 0 && (strstr(resp, " 501 ") || strstr(resp, " 404 ") || strstr(resp, " 405 "))) {
        fprintf(stderr, "[estereo] la página no muestra el resultado: está corriendo el servidor "
                        "VIEJO de ~/vision. Ciérralo y arranca: cd ~/Algoritmo_Pi5/camaras && "
                        "python3 iniciar.py\n");
    } else {
        fprintf(stderr, "[estereo] no se pudo publicar el resultado en %s\n", url);
    }
}

int estereo_gmp(const EstereoConfig *cfg, char tipos[ESTEREO_MAX_PIEZAS + 1],
                char *error, size_t errlen) {
    EstereoDetalle det;
    int n = estereo_gmp_detalle(cfg, &det, error, errlen);
    memcpy(tipos, det.tipos, sizeof det.tipos);
    return n;
}

int estereo_gmp_detalle(const EstereoConfig *cfg, EstereoDetalle *det,
                        char *error, size_t errlen) {
    memset(det, 0, sizeof *det);
    char *tipos = det->tipos;
    EstereoConfig vacio = {0};
    if (cfg == NULL) cfg = &vacio;   /* todo por defecto */
    const char *script = cfg->script;
#ifdef SCRIPT_POR_DEFECTO
    if (script == NULL) script = SCRIPT_POR_DEFECTO;
#endif
    if (script == NULL) {
        poner_error(error, errlen, "falta la ruta de pedir_imagenes.py (cfg.script)");
        return -1;
    }
    if ((cfg->foto_izq == NULL) != (cfg->foto_der == NULL) ||
        (cfg->ip_izq == NULL) != (cfg->ip_der == NULL)) {
        poner_error(error, errlen, "las fotos (o las IPs) izquierda y derecha van juntas");
        return -1;
    }

    /* ---- 1) Lanzar Python: pide las dos fotos y las manda por stdout ---------- */
    char ancho[16], alto[16];
    snprintf(ancho, sizeof ancho, "%d", ESTEREO_ANCHO);
    snprintf(alto, sizeof alto, "%d", ESTEREO_ALTO);
    const char *python = cfg->python ? cfg->python : "python3";
    const char *argv[24];
    int a = 0;
    argv[a++] = python;
    argv[a++] = script;
    argv[a++] = "--ancho"; argv[a++] = ancho;
    argv[a++] = "--alto";  argv[a++] = alto;
    if (cfg->foto_izq) { argv[a++] = "--izq";    argv[a++] = cfg->foto_izq;
                         argv[a++] = "--der";    argv[a++] = cfg->foto_der; }
    if (cfg->ip_izq)   { argv[a++] = "--ip-izq"; argv[a++] = cfg->ip_izq;
                         argv[a++] = "--ip-der"; argv[a++] = cfg->ip_der; }
    if (cfg->guardar)  { argv[a++] = "--guardar"; argv[a++] = cfg->guardar; }
    if (cfg->servidor) { argv[a++] = "--servidor"; argv[a++] = cfg->servidor; }
    if (cfg->invertir) { argv[a++] = "--invertir"; }
    argv[a] = NULL;

    int tubo[2];
    if (pipe(tubo) != 0) {
        poner_error(error, errlen, "pipe: %s", strerror(errno));
        return -1;
    }
    pid_t pid = fork();
    if (pid < 0) {
        close(tubo[0]); close(tubo[1]);
        poner_error(error, errlen, "fork: %s", strerror(errno));
        return -1;
    }
    if (pid == 0) {   /* hijo: stdout -> pipe; stderr se queda en la terminal */
        dup2(tubo[1], STDOUT_FILENO);
        close(tubo[0]); close(tubo[1]);
        execvp(python, (char *const *)argv);
        _exit(127);
    }
    close(tubo[1]);

    /* ---- 2) Recibir las dos fotos ---------------------------------------------- */
    const long long limite = ahora_ms() + 1000LL * (cfg->timeout_s > 0 ? cfg->timeout_s : 60);
    unsigned char *crudo = malloc(2 * BYTES_FOTO);
    unsigned char *izq = malloc(BYTES_FOTO);
    unsigned char *der = malloc(BYTES_FOTO);
    int resultado = -1;
    if (crudo == NULL || izq == NULL || der == NULL) {
        poner_error(error, errlen, "sin memoria para las fotos");
        close(tubo[0]);
        kill(pid, SIGKILL);
        waitpid(pid, NULL, 0);
        goto fin;
    }
    int lectura = leer_exacto(tubo[0], crudo, 2 * BYTES_FOTO, limite);
    close(tubo[0]);
    int matado = 0;
    /* Con las fotos completas Python sólo tiene que salir; si no llegaron, 2 s para
     * que termine (su mensaje de error ya salió por stderr) y si no, se mata. */
    int status = esperar_hijo(pid, lectura == 0 ? limite + 5000 : ahora_ms() + 2000, &matado);
    if (lectura == -2) {
        poner_error(error, errlen, "pedir_imagenes.py no mandó las fotos en %d s",
                    cfg->timeout_s > 0 ? cfg->timeout_s : 60);
        goto fin;
    }
    if (lectura != 0 || matado || status < 0 || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        if (status >= 0 && WIFEXITED(status) && WEXITSTATUS(status) == 127)
            poner_error(error, errlen, "no se pudo ejecutar '%s %s'", python, script);
        else
            poner_error(error, errlen, "pedir_imagenes.py falló (ver su mensaje arriba)");
        goto fin;
    }

    /* ---- 3) Procesar: TODA la visión estéreo está en estereoGMP ----------------- */
    a_columnas(crudo, izq);
    a_columnas(crudo + BYTES_FOTO, der);
    enum { M = ESTEREO_MAX_PIEZAS };
    char t[M];
    enum { NZ = ESTEREO_NZ };
    double n = 0, cI[M * 4], cD[M * 4], ord[M], dg[2 * 7], med[M * 2];
    double pI[M * NZ], pD[M * NZ];
    estereoGMP_initialize();
    estereoGMP(izq, der, t, &n, cI, cD, ord, dg, med, pI, pD);
    estereoGMP_terminate();

    /* MATLAB devuelve por columnas: cI(k, j) = cI[k + M*j], dg(cam, j) = dg[cam + 2*j] */
    det->n_izq = (int)dg[0 + 2 * 0];
    det->n_der = (int)dg[1 + 2 * 0];
    for (int c = 0; c < 2; ++c) {
        det->contornos[c] = (int)dg[c + 2 * 1];
        det->por_tamano[c] = (int)dg[c + 2 * 2];
        det->por_interior[c] = (int)dg[c + 2 * 3];
        det->por_fondo[c] = (int)dg[c + 2 * 4];
        det->ignorados[c] = (int)dg[c + 2 * 5];
        det->por_relleno[c] = (int)dg[c + 2 * 6];
    }
    for (int k = 0; k < M; ++k)
        for (int j = 0; j < 4; ++j) {
            det->caja_izq[k][j] = cI[k + M * j];
            det->caja_der[k][j] = cD[k + M * j];
        }

    /* ---- 4) Sólo G/M/P de regreso ----------------------------------------------- */
    int cuantas = (int)n;
    if (cuantas < 0) cuantas = 0;
    if (cuantas > ESTEREO_MAX_PIEZAS) cuantas = ESTEREO_MAX_PIEZAS;
    for (int k = 0; k < cuantas; ++k) {
        if (t[k] != 'G' && t[k] != 'M' && t[k] != 'P') {
            poner_error(error, errlen, "la pieza %d salió sin tipo ('%c')", k + 1, t[k]);
            tipos[0] = '\0';
            goto fin;
        }
        tipos[k] = t[k];
        det->orden[k] = (int)ord[k] - 1;   /* MATLAB cuenta desde 1 */
        det->rel[k] = med[k + M * 0];
        det->hd[k] = med[k + M * 1];
        for (int z = 0; z < NZ; ++z) {
            det->perfil_izq[k][z] = pI[k + M * z];
            det->perfil_der[k][z] = pD[k + M * z];
        }
    }
    tipos[cuantas] = '\0';
    det->n = cuantas;
    resultado = cuantas;

    /* ---- 5) Mostrarlo en la página del servidor de cámaras ------------------------ */
    if (!cfg->no_publicar && cfg->foto_izq == NULL && cfg->ip_izq == NULL)
        publicar(cfg->servidor ? cfg->servidor : SERVIDOR_POR_DEFECTO, det);

fin:
    free(crudo);
    free(izq);
    free(der);
    return resultado;
}
