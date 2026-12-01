// frontal.hpp - cámara frontal: foto -> ArUco (OpenCV) -> visionProcess (MATLAB).
// Usa tal cual los encabezados de TokenBaseIdentification (vision_frontal/).
#pragma once

#include <array>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#ifndef DIR_FOTOS
#define DIR_FOTOS "."
#endif

#include "afin.hpp"
#include "aruco_detect.hpp"
#include "camera_capture.hpp"
#include "vision_api.hpp"

// Lo que ve la cámara frontal, en píxeles (origen abajo a la izquierda).
struct DeteccionFrontal {
    std::optional<Point> ficha;                  // la ficha más cercana (o ninguna)
    std::array<std::optional<Point>, 3> bases;   // grande, mediana, pequeña (tags 376 503 562)
    int marcadores = 0;
};

class CamaraFrontal {
public:
    // foto vacía = webcam `camara`; si no, se lee ese archivo (para probar).
    CamaraFrontal(std::string foto, int camara) : foto_(std::move(foto)), camara_(camara) {}

    DeteccionFrontal detectar() {
        cv::Mat raw = foto_.empty() ? capturar() : cv::imread(foto_, cv::IMREAD_COLOR);
        if (raw.empty()) throw std::runtime_error("cámara frontal: no hay imagen (" + fuente() + ")");
        const cv::Mat bgr = vision::toLibrarySize(raw);   // 1920x1080, como la calibración

        const vision::MarkerSet m = aruco_.detect(bgr);
        cv::Mat rgb;
        cv::cvtColor(bgr, rgb, cv::COLOR_BGR2RGB);
        if (!rgb.isContinuous()) rgb = rgb.clone();
        const vision::FrameResult r = vis_.process(rgb.data, m);

        DeteccionFrontal d;
        d.marcadores = static_cast<int>(m.count);
        if (r.token.found) d.ficha = Point{r.token.x, r.token.y};
        for (int k = 0; k < 3; ++k)
            if (r.bases[k].valid) d.bases[k] = Point{r.bases[k].x, r.bases[k].y};
        guardar(bgr, d);
        return d;
    }

    // Última foto (frontal.png, la misma que vio la visión; sirve para --foto-frontal) y la
    // misma con lo detectado encima (frontal_marcas.jpg): bases en verde, ficha en rojo.
    static void guardar(const cv::Mat& bgr, const DeteccionFrontal& d) {
        const auto px = [&](Point p) { return cv::Point(cvRound(p.x), cvRound(bgr.rows - 1 - p.y)); };
        cv::Mat marcas = bgr.clone();
        const char* nombre[3] = {"BigC", "MediumC", "SmallC"};
        for (int k = 0; k < 3; ++k)
            if (d.bases[k]) {
                cv::circle(marcas, px(*d.bases[k]), 14, {0, 255, 0}, 4);
                cv::putText(marcas, nombre[k], px(*d.bases[k]) + cv::Point(20, -20),
                            cv::FONT_HERSHEY_SIMPLEX, 1.2, {0, 255, 0}, 3);
            }
        if (d.ficha) cv::circle(marcas, px(*d.ficha), 60, {0, 0, 255}, 5);
        cv::putText(marcas, d.ficha ? "ficha" : "SIN FICHA", {30, 60}, cv::FONT_HERSHEY_SIMPLEX, 1.8,
                    d.ficha ? cv::Scalar(0, 0, 255) : cv::Scalar(0, 165, 255), 4);
        cv::imwrite(std::string(DIR_FOTOS) + "/frontal.png", bgr);
        cv::imwrite(std::string(DIR_FOTOS) + "/frontal_marcas.jpg", marcas);
    }

    std::string fuente() const { return foto_.empty() ? "webcam " + std::to_string(camara_) : foto_; }

private:
    cv::Mat capturar() {
        cv::Mat raw;
        if (!vision::captureFrame(camara_, 1280, 720, raw)) return {};
        return raw;
    }

    std::string foto_;
    int camara_;
    vision::Vision vis_;          // inicializa la biblioteca de MATLAB una vez
    vision::ArucoFinder aruco_;
};
