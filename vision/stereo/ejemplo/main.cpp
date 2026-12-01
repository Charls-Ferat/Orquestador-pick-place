// Ejemplo: pide las fotos al servidor de cámaras, recibe G/M/P.
//   ./ejemplo                         (servidor http://10.42.0.1:8080)
//   ./ejemplo --servidor http://IP:PUERTO
//   ./ejemplo --izq foto_izq.jpg --der foto_der.jpg      (fotos en archivo, para probar)
#include <cstring>
#include <iostream>

#include "estereo.h"

int main(int argc, char** argv) {
    EstereoConfig cfg{};   // todo en cero = valores por defecto
    for (int i = 1; i + 1 < argc; i += 2) {
        if (!std::strcmp(argv[i], "--servidor")) cfg.servidor = argv[i + 1];
        else if (!std::strcmp(argv[i], "--izq")) cfg.foto_izq = argv[i + 1];
        else if (!std::strcmp(argv[i], "--der")) cfg.foto_der = argv[i + 1];
    }

    char tipos[ESTEREO_MAX_PIEZAS + 1];   // aquí llegan las letras, p. ej. "MPG"
    char error[256];
    const int n = estereo_gmp(&cfg, tipos, error, sizeof error);

    if (n < 0) {
        std::cerr << "Error: " << error << "\n";
        return 2;
    }
    if (n == 0) {
        std::cout << "No hay fichas\n";
        return 1;
    }
    std::cout << "Recoger: " << tipos[0] << "   (todas: " << tipos << ")\n";
    return 0;
}
