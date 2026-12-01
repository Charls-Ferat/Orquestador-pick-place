# estereo_gmp: visión estéreo (G, M, P) para tu C++

Una sola función: le pide las dos fotos al servidor de las ESP32-CAM, las procesa y
te devuelve el tipo de cada ficha. Además publica el resultado (fotos con cajas,
tamaños y forma 3D) en la página `http://10.42.0.1:8080`.

```
estereo_gmp/
├── include/estereo.h        ← lo único que incluyes en tu C++
├── src/                     estereo.c (pide las fotos, llama a la visión, publica)
├── generado/                visión estéreo generada por MATLAB Coder (no editar)
├── python/pedir_imagenes.py lo lanza estereo.c (no hace falta tocarlo)
├── camaras/                 servidor de las cámaras (iniciar.py + servidor.py)
├── ejemplo/main.cpp         ejemplo de uso
├── CMakeLists.txt           para add_subdirectory()
└── compilar.sh              sin CMake: lib/libestereo_gmp.a + ejemplo
```

## Una vez en la Raspberry Pi

```bash
sudo apt install build-essential cmake python3-pil
```

Y deja corriendo el servidor de las cámaras (en otra terminal):

```bash
cd estereo_gmp/camaras && python3 iniciar.py
```

## En tu código C++

```cpp
#include "estereo.h"

EstereoConfig cfg{};                       // todo por defecto
char tipos[ESTEREO_MAX_PIEZAS + 1];        // llegan las letras, p. ej. "MPG"
char error[256];
int n = estereo_gmp(&cfg, tipos, error, sizeof error);
// n = cuántas fichas (0..16), -1 = error (el motivo en `error`)
// tipos[0] = la ficha a recoger: 'G', 'M' o 'P'
// orden: primero la más cercana; misma altura -> primero la de la derecha
```

## Compilar tu programa

**Con CMake** (recomendado): copia la carpeta `estereo_gmp` dentro de tu proyecto y en
tu `CMakeLists.txt`:

```cmake
add_subdirectory(estereo_gmp)
target_link_libraries(tu_programa PRIVATE estereo_gmp)
```

**Sin CMake:**

```bash
cd estereo_gmp && ./compilar.sh
g++ -std=c++17 tu_programa.cpp -I estereo_gmp/include -L estereo_gmp/lib -lestereo_gmp -lm -o tu_programa
```

## Probar el ejemplo

```bash
cd estereo_gmp && ./compilar.sh && ./ejemplo_estereo
```

Sin cámaras, con las fotos de prueba que vienen en `prueba/`:

```bash
./ejemplo_estereo --izq prueba/estereo_izq_1600.jpg --der prueba/estereo_der_1600.jpg
```

## Opciones de `EstereoConfig` (todas opcionales)

| Campo | Para qué |
|---|---|
| `servidor` | otra dirección del servidor de cámaras (por defecto `http://10.42.0.1:8080`) |
| `invertir = 1` | si la cámara 2 del servidor es la izquierda |
| `foto_izq`, `foto_der` | usar fotos en archivo en vez de las cámaras |
| `guardar` | carpeta donde guardar las dos fotos usadas |
| `no_publicar = 1` | no mandar el resultado a la página |
| `python` | otro intérprete de Python (con Pillow); por defecto `python3` |
| `timeout_s` | segundos máximos para recibir las fotos (por defecto 60) |

`estereo_gmp_detalle()` da además las cajas, el H/D y el perfil 3D de cada ficha
(ver `include/estereo.h`).

## Notas

- Las fotos deben ser de **1600×1200** (UXGA de las ESP32-CAM). Si cambias la
  resolución de las cámaras hay que regenerar `generado/` en MATLAB.
- No muevas la carpeta después de compilar con CMake: la ruta de
  `python/pedir_imagenes.py` queda guardada. Si la mueves, vuelve a compilar.
- Si tu programa ya enlaza otra biblioteca de MATLAB Coder (p. ej. la de tokens), usa
  `-DESTEREO_SIN_RUNTIME_MATLAB=ON` para no repetir `rt_nonfinite`.
