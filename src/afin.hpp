// afin.hpp - cámara frontal (px) -> robot BASE (mm).
#pragma once

#include <array>
#include <cmath>
#include <stdexcept>
#include <utility>

struct Point {
    double x, y;
};

struct AffineTransform {
    // X_robot = a*x_cam + b*y_cam + tx
    // Y_robot = c*x_cam + d*y_cam + ty
    double a, b, tx;
    double c, d, ty;

    Point transform(Point p) const { return {a * p.x + b * p.y + tx, c * p.x + d * p.y + ty}; }
};

// Resuelve un sistema 3x3 por eliminación de Gauss.
inline std::array<double, 3> solve3(double A[3][3], double b[3]) {
    double M[3][4];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) M[i][j] = A[i][j];
        M[i][3] = b[i];
    }
    for (int i = 0; i < 3; ++i) {
        int pivot = i;
        for (int j = i + 1; j < 3; ++j)
            if (std::abs(M[j][i]) > std::abs(M[pivot][i])) pivot = j;
        if (std::abs(M[pivot][i]) < 1e-12) throw std::runtime_error("Singular calibration matrix.");
        for (int j = 0; j < 4; ++j) std::swap(M[i][j], M[pivot][j]);
        const double divisor = M[i][i];
        for (int j = i; j < 4; ++j) M[i][j] /= divisor;
        for (int k = 0; k < 3; ++k) {
            if (k == i) continue;
            const double factor = M[k][i];
            for (int j = i; j < 4; ++j) M[k][j] -= factor * M[i][j];
        }
    }
    return {M[0][3], M[1][3], M[2][3]};
}

// Ajuste por mínimos cuadrados. Igual que en AffineTrans.cpp: el ciclo usa los primeros
// 4 de los 6 puntos (i < 4).
inline AffineTransform calibrate(const std::array<Point, 6>& camera,
                                 const std::array<Point, 6>& robot) {
    double ATA[3][3] = {};
    double ATX[3] = {};
    double ATY[3] = {};
    for (int i = 0; i < 4; ++i) {
        const double v[3] = {camera[i].x, camera[i].y, 1.0};
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) ATA[r][c] += v[r] * v[c];
            ATX[r] += v[r] * robot[i].x;
            ATY[r] += v[r] * robot[i].y;
        }
    }
    const auto x = solve3(ATA, ATX);
    const auto y = solve3(ATA, ATY);
    return {x[0], x[1], x[2], y[0], y[1], y[2]};
}

// Calibración: cámara (px, origen abajo a la izquierda) y robot BASE (mm).
inline AffineTransform calibracionFrontal() {
    const std::array<Point, 6> camera = {{
		{675.04, 745.7},
		{1610.8, 1040},
		{1396.1, 331.09},
		{962.29, 510.32},
		{218.23, 149.97},
		{57.875, 815.97}
}};
    const std::array<Point, 6> robot = {{{256.7, -47.2}, {173.3, 245.8}, {379.2, 163.8}, {328.1, 38.4}, {415.8, -182.8}, {219.7, -244.7}}};
    return calibrate(camera, robot);
}

// La Z para agarrar ya no es fija (ROBOT_Z = -3.0 en AffineTrans.cpp): depende del tipo de
// ficha, ver kZficha en orquestador.cpp.
