function [tipos, nPiezas, cajasIzq, cajasDer, orden, diag, medidas, perfIzq, perfDer] = estereoGMP(rgbIzq, rgbDer) %#codegen
%ESTEREOGMP  TODA la visión estereoscópica en un solo archivo (para MATLAB Coder).
%
%   [tipos, nPiezas, cajasIzq, cajasDer, orden, diag, medidas, perfIzq, perfDer] = estereoGMP(rgbIzq, rgbDer)
%
%   Entradas (tamaño FIJO, el mismo en las dos; ver ../generar_librerias.m):
%     rgbIzq, rgbDer  uint8 [H W 3], fotos de la cámara estéreo izquierda y derecha
%   Salidas:
%     tipos    char 1x16: 'G', 'M' o 'P' por pieza, el resto '-'
%     nPiezas  piezas vistas por las dos cámaras (<= 16)
%   Para ver qué pasó (lo usan la terminal y la página del servidor de cámaras):
%     cajasIzq 16x4  [x0 y0 x1 y1] (px, base 1) de lo que detectó la cámara izquierda,
%                    en orden de detección (la fila k va con la fila k de cajasDer)
%     cajasDer 16x4  lo mismo en la cámara derecha
%     orden    1x16  tipos(k) es la pieza orden(k) de cajasIzq/cajasDer
%     diag     2x7   una fila por cámara (izq, der):
%                    [detectadas, contornos, descartadas por tamaño/pocos bordes,
%                     por no ser claras por dentro, por fondo claro alrededor,
%                     contornos ignorados por pasar del máximo,
%                     por no llenar su caja de blanco (ArUco, placa de una base)]
%     medidas  16x2  por pieza, en el orden de tipos: [alto/ancho, H/D]; H/D es el valor
%                    que se compara con p.rangoP / rangoM / rangoG (criterio 3)
%     perfIzq  16x25 forma 3D, en el orden de tipos: radio de la MITAD IZQUIERDA (la mide
%                    la cámara izquierda) a 25 alturas, de la base (z = 0) a la tapa
%                    (z = H/D); en unidades del diámetro (radio ~0.5)
%     perfDer  16x25 lo mismo para la MITAD DERECHA (cámara derecha)
%
%   ORDEN de tipos (el mismo que usa el C++ para emparejar con los tokens):
%   primero la pieza más cercana a las cámaras (la más baja en la foto); las
%   que tienen la base casi a la misma altura (p.tolFila px) forman una fila y
%   van de DERECHA a IZQUIERDA (primero la de la derecha).
%
%   Pasos (todas las funciones están abajo, en este mismo archivo):
%     aGris -> filtroBordes (Gauss 5x5 + Sobel) -> detectarPiezas (contornos,
%     brillo, orden) -> medirPieza (silueta, elipses, H/D) -> clasificarPieza
%     (rangos de parametrosPiezas) -> ordenarPorFilas
%
%   Se genera en UN solo archivo C (FilePartitionMethod = 'SingleFile') con
%   generar_librerias('Cuales', {'estereo'}). Lo llama src/estereo/estereo.c.

p = parametrosPiezas();
grisI = aGris(rgbIzq);
grisD = aGris(rgbDer);
[n, t, medIzq, ~, resumen, pI, pD, cajasIzq, cajasDer, diag] = procesarPiezasEstereo(grisI, grisD, p);
nPiezas = n;

% Orden final: por filas (borde inferior, de abajo hacia arriba) y dentro de
% cada fila de derecha a izquierda (centro x en la cámara izquierda).
o = ordenarPorFilas(medIzq(:, 4), medIzq(:, 5), n, p.tolFila);
orden = o';
tipos = repmat('-', 1, 16);
medidas = zeros(16, 2);
perfIzq = zeros(16, 25);
perfDer = zeros(16, 25);
for k = 1:n
    tipos(k) = t(o(k));
    medidas(k, :) = resumen(o(k), 1:2);
    perfIzq(k, :) = pI(o(k), :);
    perfDer(k, :) = pD(o(k), :);
end
end
