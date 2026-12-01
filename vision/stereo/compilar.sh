#!/usr/bin/env bash
# compilar.sh - SIN CMake: compila la biblioteca (lib/libestereo_gmp.a) y el ejemplo.
#   ./compilar.sh            -> lib/libestereo_gmp.a  y  ./ejemplo_estereo
# Después, tu programa:
#   g++ -std=c++17 tu_programa.cpp -I RUTA/estereo_gmp/include -L RUTA/estereo_gmp/lib -lestereo_gmp -lm
set -euo pipefail
AQUI="$(cd "$(dirname "$0")" && pwd)"
OBJ="$AQUI/build_obj"
mkdir -p "$OBJ" "$AQUI/lib"
rm -f "$OBJ"/*.o
cd "$OBJ"
gcc -O2 -std=c11 -c -DESTEREO_DIR="\"$AQUI\"" -I"$AQUI/include" -I"$AQUI/src" -I"$AQUI/generado" \
    "$AQUI"/generado/*.c "$AQUI/src/estereo.c"
ar rcs "$AQUI/lib/libestereo_gmp.a" "$OBJ"/*.o
cd "$AQUI"
g++ -O2 -std=c++17 ejemplo/main.cpp -I"$AQUI/include" -L"$AQUI/lib" -lestereo_gmp -lm -o ejemplo_estereo
echo "Listo: lib/libestereo_gmp.a y ./ejemplo_estereo"
