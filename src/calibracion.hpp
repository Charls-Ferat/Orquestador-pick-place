// calibracion.hpp - lee calibracion.txt (lo escribe calibrar.py): los 6 puntos cámara -> robot y 
// las alturas Z. 
#pragma once

#include <array>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "afin.hpp"

#ifndef CALIBRACION
#define CALIBRACION "calibracion.txt"
#endif

// Índice 0 = BigC (G), 1 = MediumC (M), 2 = SmallC (P): el orden de las bases en la visión.
struct Calibracion {
    std::array<Point, 6> camara{}, robot{};
    AffineTransform T{};
    std::array<double, 3> zFicha{}, zBase{};
};

inline Calibracion leerCalibracion(const std::string& ruta = CALIBRACION) {
    std::ifstream f(ruta);
    if (!f) throw std::runtime_error("no se puede abrir " + ruta + " (corre python3 tools/calibrar.py)");
    const auto error = [&](int n, const std::string& msg) {
        return std::runtime_error(ruta + ", línea " + std::to_string(n) + ": " + msg);
    };
    Calibracion c;
    int puntos = 0, n = 0;
    std::array<bool, 3> hayZf{}, hayZb{};
    for (std::string linea; std::getline(f, linea);) {
        ++n;
        linea = linea.substr(0, linea.find('#'));
        std::istringstream s(linea);
        std::string clave, nombre;
        if (!(s >> clave)) continue;
        if (clave == "punto") {
            if (puntos == 6) throw error(n, "hay más de 6 puntos");
            if (!(s >> c.camara[puntos].x >> c.camara[puntos].y >> c.robot[puntos].x >> c.robot[puntos].y))
                throw error(n, "un punto lleva 4 números: x_camara y_camara X_robot Y_robot");
            ++puntos;
        } else if (clave == "z_ficha" || clave == "z_base") {
            double z;
            if (!(s >> nombre >> z)) throw error(n, clave + " lleva un nombre y un número");
            const bool ficha = clave == "z_ficha";
            const char* nombres[3][2] = {{"G", "BigC"}, {"M", "MediumC"}, {"P", "SmallC"}};
            int k = -1;
            for (int i = 0; i < 3; ++i)
                if (nombre == nombres[i][ficha ? 0 : 1]) k = i;
            if (k < 0) throw error(n, "nombre desconocido '" + nombre + (ficha ? "' (G, M o P)" : "' (BigC, MediumC o SmallC)"));
            (ficha ? c.zFicha : c.zBase)[k] = z;
            (ficha ? hayZf : hayZb)[k] = true;
        } else {
            throw error(n, "no se entiende '" + clave + "'");
        }
    }
    if (puntos != 6) throw std::runtime_error(ruta + ": se necesitan 6 puntos y hay " + std::to_string(puntos));
    for (int k = 0; k < 3; ++k)
        if (!hayZf[k] || !hayZb[k]) throw std::runtime_error(ruta + ": faltan z_ficha o z_base");
    c.T = calibrate(c.camara, c.robot);
    return c;
}
