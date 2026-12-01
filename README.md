# Orquestador pick & place (Raspberry Pi 5 + Lite 6)

```
Orquestador/
├── ejecutar.sh              compila y corre (robot SIMULADO salvo --robot-real)
├── calibracion.txt          matriz cámara -> robot (6 puntos) y alturas Z
├── calibrar.py              actualiza calibracion.txt y muestra el error
├── src/orquestador.cpp      scheduler + hilos 1, 2 y 3
├── src/frontal.hpp          hilo 1: webcam -> ArUco (OpenCV) -> visionProcess (MATLAB)
├── src/afin.hpp             WebCam2Robot/AffineTrans.cpp (solve3 + calibrate)
├── src/calibracion.hpp      lee calibracion.txt
├── robot/robot.py           hilo 3: mueve el Lite 6 (movimientos de charly_test4.py)
├── vision_frontal/          TokenBaseIdentification: encabezados + visionlib generada
└── estereo_gmp/             hilo 2: visión estéreo (StereoVision) + servidor de cámaras
```

## Flujo

1. Los scripts 1 (cámara frontal) y 2 (estéreo) corren en paralelo.
2. El scheduler espera los dos datos: la X, Y, Z de la ficha y de las bases, y la letra P/M/G.
3. Manda el `PICK` al robot: la ficha va a la base de su tamaño (P → SmallC, M → MediumC,
   G → BigC). La X, Y de la ficha y de la base salen de la cámara frontal. La Z para
   agarrar depende del tipo (P 1.5, M 5.7, G 11.0 mm) y la Z de cada base es la de
   `charly_test4.py` (SmallC 40, MediumC 50, BigC 70). Todo está en `calibracion.txt`.
4. Cuando el robot ya tiene la ficha y está sobre la base avisa **DEPOSITANDO**, y se
   vuelven a correr los scripts 1 y 2 sin que el brazo estorbe en la mesa.
5. Deja la ficha, vuelve a HOME y sigue con la siguiente, hasta que no quedan fichas.

## En la Raspberry Pi

Una sola vez:

```bash
sudo apt install build-essential cmake libopencv-dev python3-pil
```

Terminal 1, el servidor de las cámaras estéreo:

```bash
cd ~/Orquestador/estereo_gmp/camaras && python3 iniciar.py
```

Terminal 2:

```bash
cd ~/Orquestador && chmod +x ejecutar.sh && ./ejecutar.sh
```

Con el robot de verdad (pide escribir SI), con el Python que tiene el SDK de xArm:

```bash
./ejecutar.sh --robot-real --python ~/vision/reto1/.venv/bin/python
```

Otras opciones: `--camara N` (webcam), `--foto-frontal F` (foto en vez de webcam),
`--izq F --der F` (fotos estéreo en archivo).

## Calibración (sin recompilar)

```bash
python3 calibrar.py                        # pide los 6 puntos uno por uno
python3 calibrar.py --desde src/afin.hpp   # o de un AffineTrans.cpp
python3 calibrar.py --ver                  # muestra la actual y su error por punto
python3 calibrar.py --probar 908 182       # cámara (px) -> robot (mm)
python3 calibrar.py --z-ficha M 5.7        # altura para agarrar G, M o P
python3 calibrar.py --z-base BigC 70       # altura de una base
```

Antes de guardar muestra el error de cada punto. La anterior queda en
`calibracion_anterior.txt`.


## Notas

- La cámara frontal elige la ficha más baja de la foto (en empate, la de la derecha) y el
  estéreo la más cercana a sus cámaras (en empate, la de la derecha): deben ser la misma.
- Si el brazo tapa una base al tomar la foto, se usa la última posición vista de esa base.
- `calibrate()` es la de `AffineTrans.cpp`: usa los primeros 4 de los 6 puntos.
- Si falta el encabezado de ArUco al compilar: `sudo apt install libopencv-contrib-dev`.
