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

% =========================================================================
function orden = ordenarPorFilas(abajo, cx, n, tol)
% Igual que orderByRows del C++: ordena por "abajo" de mayor a menor, agrupa
% en una fila lo que esté a <= tol px de la primera pieza de la fila y ordena
% cada fila por cx de mayor a menor: primero la de la derecha (sort es estable).
orden = (1:16)';
if n < 1
    return;
end
[~, o] = sort(abajo(1:n), 'descend');
i = 1;
while i <= n
    j = i;
    while j < n && abs(abajo(o(j + 1)) - abajo(o(i))) <= tol
        j = j + 1;
    end
    fila = o(i:j);
    [~, o2] = sort(cx(fila), 'descend');
    o(i:j) = fila(o2);
    i = j + 1;
end
orden(1:n) = o;
end

function g = aGris(rgb)
% La misma conversión a gris del flujo de MATLAB (ejecutarPiezas).
g = uint8(0.2989 * double(rgb(:, :, 1)) + 0.5870 * double(rgb(:, :, 2)) + ...
          0.1140 * double(rgb(:, :, 3)));
end

% =========================================================================
function p = parametrosPiezas()
%PARAMETROSPIEZAS  Parámetros del algoritmo de piezas en estéreo.
%   p = parametrosPiezas() devuelve una estructura con valores double.
%   Aquí es donde se cambian los rangos de clasificación G / M / P.
%
%   La estructura es compatible con MATLAB Coder: en la librería C se
%   convierte en un struct que se pasa a procesarPiezasEstereo().

% --- Filtro de bordes (kernel de Sobel sobre la imagen suavizada) ---------
p.umbralBorde    = 0.20;  % fracción del máximo de la magnitud del gradiente

% --- Filtros para aceptar un contorno como pieza --------------------------
p.pixBordeMin    = 150;   % píxeles de borde mínimos del contorno
p.anchoMin       = 40;    % ancho mínimo de la pieza en la imagen (px)
p.anchoMax       = 280;   % ancho máximo (px): más grande se ignora (p. ej. las bases/torres)
p.altoMin        = 30;    % alto mínimo (px)
p.altoMax        = 280;   % alto máximo (px): más grande se ignora
p.brilloPiezaMin = 0.60;  % brillo medio mínimo dentro de la pieza (0..1)
p.rellenoMin     = 0.60;  % fracción mínima de la caja que es blanca (> umbralRelleno);
                          % las fichas de prueba llenan 0.72-0.79, un ArUco o la placa
                          % de una base con huecos llenan menos
p.umbralRelleno  = 0.55;  % brillo a partir del cual un píxel cuenta como "blanco"
p.brilloFondoMax = 0.35;  % brillo medio máximo alrededor de la pieza (0..1)
                          % (0.20 con las fotos de prueba; la tela real en B/N es más clara)

% --- ROI y orden de recorrido ---------------------------------------------
p.margenROI      = 12;    % px extra alrededor de la pieza al recortar
p.tolFila        = 15;    % px: bases casi a la misma altura -> de derecha a izquierda
p.huecoMax       = 6;     % px de hueco oscuro tolerado dentro de la silueta

% --- Clasificación G / M / P -----------------------------------------------
% criterio = 1 -> alto en píxeles medido en la columna central
%                 (depende de la distancia: la misma pieza se ve más alta cerca)
% criterio = 2 -> relación alto/ancho en la imagen (no depende de la distancia)
% criterio = 3 -> altura real estimada / diámetro (además corrige la
%                 inclinación de la cámara; es el más estable)
p.criterio       = 3;
% Rangos [mínimo máximo] en las unidades del criterio elegido.
% Calibrados con las fotos de ejemplo usando criterio 3, donde se midió:
%   pequeña ~0.20, mediana ~0.32, grande ~0.48 (altura / diámetro).
% Si usas criterio = 1, pon aquí tus rangos en píxeles (ej. [80 120]).
p.rangoP         = [0.00 0.26];
p.rangoM         = [0.26 0.40];
p.rangoG         = [0.40 5.00];

% --- Escala y calibración estéreo (opcionales) ----------------------------
p.diametro_mm    = 0;     % diámetro real de las piezas; 0 = unidades de diámetro
p.focal_px       = 0;     % distancia focal en píxeles (0 = sin calibrar)
p.baseline_mm    = 0;     % separación entre cámaras en mm (0 = sin calibrar)
end

% =========================================================================
function [nPiezas, tipos, medIzq, medDer, resumen, perfilIzq, perfilDer, cajasI, cajasD, diag] = ...
    procesarPiezasEstereo(imgIzq, imgDer, p)
%PROCESARPIEZASESTEREO  Función principal de la librería (compatible con C).
%
%   [nPiezas, tipos, medIzq, medDer, resumen, perfilIzq, perfilDer] = ...
%       procesarPiezasEstereo(imgIzq, imgDer, p)
%
%   Entradas
%     imgIzq, imgDer : imágenes uint8 en escala de grises (alto x ancho) de
%                      la cámara izquierda y de la cámara derecha
%     p              : parametrosPiezas()
%
%   Salidas (tamaño fijo; sólo las primeras nPiezas filas son válidas)
%     nPiezas   : piezas encontradas en las dos cámaras
%     tipos     : char 1x16, tipos(k) = 'G', 'M' o 'P'  (k = orden de cercanía)
%     medIzq    : 16x14, medidas en la cámara izquierda (ver medirPieza):
%                 [x0 y0 x1 y1 cx cy ancho alto b HD xa ya xb yb]
%     medDer    : 16x14, lo mismo en la cámara derecha
%     resumen   : 16x5, [relacion HD altura disparidad profundidad]
%                 relacion    = alto/ancho (promedio de las dos cámaras)
%                 HD          = altura real / diámetro (promedio)
%                 altura      = HD * p.diametro_mm (o HD si diametro_mm = 0)
%                 disparidad  = cx izquierda - cx derecha (px)
%                 profundidad = focal*baseline/disparidad (0 si no hay calibración)
%     perfilIzq : 16x25, radio de la MITAD IZQUIERDA (lo aporta la cámara
%                 izquierda) a 25 alturas, de la base hacia arriba
%     perfilDer : 16x25, radio de la MITAD DERECHA (lo aporta la cámara derecha)
%
%   La pieza k de la cámara izquierda se empareja con la pieza k de la
%   cámara derecha (mismo orden de recorrido en las dos fotos).

MAXP = 16;
NZ = 25;

tipos     = repmat('-', 1, MAXP);
medIzq    = zeros(MAXP, 14);
medDer    = zeros(MAXP, 14);
resumen   = zeros(MAXP, 5);
perfilIzq = zeros(MAXP, NZ);
perfilDer = zeros(MAXP, NZ);

% 1) Filtro de bordes (Gauss + Sobel)
[magI, suaveI] = filtroBordes(double(imgIzq) / 255);
[magD, suaveD] = filtroBordes(double(imgDer) / 255);

% 2) Detección y orden (la más cercana primero)
[cajasI, nI, diagI] = detectarPiezas(magI, suaveI, p, MAXP);
[cajasD, nD, diagD] = detectarPiezas(magD, suaveD, p, MAXP);
diag = [diagI; diagD];
nPiezas = min(nI, nD);

escala = 1;
if p.diametro_mm > 0
    escala = p.diametro_mm;
end

% 3) Recorrer las piezas en orden: ROI, centro, alto, tipo y mitades
for k = 1:nPiezas
    [mI, rIzq, ~] = medirPieza(suaveI, cajasI(k, :), p, NZ);
    [mD, ~, rDer] = medirPieza(suaveD, cajasD(k, :), p, NZ);
    medIzq(k, :) = mI;
    medDer(k, :) = mD;

    rel = 0;
    if mI(7) > 0 && mD(7) > 0
        rel = 0.5 * (mI(8) / mI(7) + mD(8) / mD(7));
    end
    HD = 0.5 * (mI(10) + mD(10));
    disparidad = mI(5) - mD(5);
    profundidad = 0;
    if p.focal_px > 0 && p.baseline_mm > 0 && disparidad > 0
        profundidad = p.focal_px * p.baseline_mm / disparidad;
    end

    if p.criterio == 1
        valor = 0.5 * (mI(8) + mD(8));
    elseif p.criterio == 2
        valor = rel;
    else
        valor = HD;
    end
    tipos(k) = clasificarPieza(valor, p);

    resumen(k, :) = [rel, HD, HD * escala, disparidad, profundidad];
    perfilIzq(k, :) = rIzq * escala;     % mitad izquierda <- cámara izquierda
    perfilDer(k, :) = rDer * escala;     % mitad derecha   <- cámara derecha
end
end

% =========================================================================
function [mag, suave] = filtroBordes(gris)
%FILTROBORDES  Resalta los bordes de las piezas con kernels de convolución.
%   [mag, suave] = filtroBordes(gris)
%     gris  : imagen en escala de grises, double en [0, 1]
%     mag   : magnitud del gradiente (Sobel); grande donde hay borde
%     suave : imagen suavizada (quita el ruido de la tela antes del Sobel)
%
%   1) Kernel gaussiano 5x5 (binomial) para quitar polvo y textura.
%   2) Kernels de Sobel en x y en y.
%   3) Magnitud = sqrt(gx^2 + gy^2).

g = [1 4 6 4 1] / 16;
kGauss = g' * g;                         % 5x5, suma 1
suave = conv2(gris, kGauss, 'same');

kx = [-1 0 1; -2 0 2; -1 0 1] / 8;       % Sobel horizontal
ky = kx';                                % Sobel vertical
gx = conv2(suave, kx, 'same');
gy = conv2(suave, ky, 'same');
mag = sqrt(gx .^ 2 + gy .^ 2);

% conv2 rellena con ceros fuera de la imagen: eso crea bordes falsos en el
% marco. Se borran 4 px del marco.
[H, W] = size(mag);
m = min([4, H, W]);
mag(1:m, :) = 0;
mag(H-m+1:H, :) = 0;
mag(:, 1:m) = 0;
mag(:, W-m+1:W) = 0;
end

% =========================================================================
function [cajas, nPiezas, diag] = detectarPiezas(mag, suave, p, maxPiezas)
%DETECTARPIEZAS  Encuentra las piezas en el mapa de bordes y las ordena.
%   [cajas, nPiezas] = detectarPiezas(mag, suave, p, maxPiezas)
%     mag, suave : salidas de filtroBordes
%     p          : parametrosPiezas()
%     cajas(k,:) = [x0 y0 x1 y1] del contorno de la pieza k (px, base 1)
%
%   Orden de recorrido: se barre la imagen desde abajo (lo más cercano a
%   las cámaras) hacia arriba; si dos piezas tienen la base casi a la misma
%   altura (p.tolFila), primero la de la derecha.

[H, W] = size(mag);
cajas = zeros(maxPiezas, 4);
nPiezas = 0;
diag = zeros(1, 7);   % [detectadas contornos tamaño interior fondo ignorados relleno]

maxMag = max(mag(:));
if maxMag <= 0
    return;
end
bordes = mag > p.umbralBorde * maxMag;

% 1) Componentes conexas (8 vecinos) del mapa de bordes ------------------
MAXC = 4096;          % antes 256: con la tela real podía llenarse antes de llegar a las piezas
comp = zeros(MAXC, 5);                 % [x0 y0 x1 y1 pixeles]
nC = 0;
visto = false(H, W);
idxB = find(bordes);
cola = zeros(numel(idxB), 1);
minPix = max(10, p.pixBordeMin / 4);

for n = 1:numel(idxB)
    s = idxB(n);
    if visto(s)
        continue;
    end
    visto(s) = true;
    cola(1) = s;
    ini = 1;
    fin = 1;
    sx = floor((s - 1) / H) + 1;
    sy = s - (sx - 1) * H;
    x0 = sx; x1 = sx; y0 = sy; y1 = sy;
    cnt = 0;
    while ini <= fin
        q = cola(ini);
        ini = ini + 1;
        qx = floor((q - 1) / H) + 1;
        qy = q - (qx - 1) * H;
        cnt = cnt + 1;
        if qx < x0, x0 = qx; end
        if qx > x1, x1 = qx; end
        if qy < y0, y0 = qy; end
        if qy > y1, y1 = qy; end
        for dx = -1:1
            nx = qx + dx;
            if nx < 1 || nx > W
                continue;
            end
            for dy = -1:1
                ny = qy + dy;
                if ny < 1 || ny > H
                    continue;
                end
                r = (nx - 1) * H + ny;
                if bordes(r) && ~visto(r)
                    visto(r) = true;
                    fin = fin + 1;
                    cola(fin) = r;
                end
            end
        end
    end
    % Lo que toca el marco de la imagen (mesa, laptop, orilla de la tela)
    % no puede ser una pieza completa.
    tocaMarco = x0 <= 6 || y0 <= 6 || x1 >= W - 5 || y1 >= H - 5;
    if cnt >= minPix && ~tocaMarco
        if nC < MAXC
            nC = nC + 1;
            comp(nC, :) = [x0 y0 x1 y1 cnt];
        else
            diag(6) = diag(6) + 1;
        end
    end
end

% 2) Unir contornos que se enciman (bordes internos, contorno partido) ---
%    Sólo si lo unido sigue teniendo tamaño de ficha: así una ficha junto a
%    una base (palos, placa, ArUco) no se une con ella y se pierde.
hubo = true;
while hubo
    hubo = false;
    for i = 1:nC
        if comp(i, 5) == 0
            continue;
        end
        for j = i + 1:nC
            if comp(j, 5) == 0
                continue;
            end
            ux0 = min(comp(i, 1), comp(j, 1));  ux1 = max(comp(i, 3), comp(j, 3));
            uy0 = min(comp(i, 2), comp(j, 2));  uy1 = max(comp(i, 4), comp(j, 4));
            cabe = (ux1 - ux0 + 1) <= p.anchoMax && (uy1 - uy0 + 1) <= p.altoMax;
            if cabe && seEnciman(comp(i, 1:4), comp(j, 1:4), 2)
                comp(i, 1) = ux0;
                comp(i, 2) = uy0;
                comp(i, 3) = ux1;
                comp(i, 4) = uy1;
                comp(i, 5) = comp(i, 5) + comp(j, 5);
                comp(j, 5) = 0;
                hubo = true;
            end
        end
    end
end

% 3) Filtros: tamaño, pieza clara por dentro, fondo oscuro alrededor ----
cand = zeros(MAXC, 4);
nK = 0;
for i = 1:nC
    if comp(i, 5) == 0
        continue;   % se unió a otro contorno
    end
    diag(2) = diag(2) + 1;
    caja = comp(i, 1:4);
    bw = caja(3) - caja(1) + 1;
    bh = caja(4) - caja(2) + 1;
    if comp(i, 5) < p.pixBordeMin || bw < p.anchoMin || bw > p.anchoMax || ...
            bh < p.altoMin || bh > p.altoMax
        diag(3) = diag(3) + 1;
        continue;
    end
    if brilloInterior(suave, caja) < p.brilloPiezaMin
        diag(4) = diag(4) + 1;
        continue;
    end
    if brilloAnillo(suave, caja) > p.brilloFondoMax
        diag(5) = diag(5) + 1;
        continue;
    end
    if relleno(suave, caja, p.umbralRelleno) < p.rellenoMin
        diag(7) = diag(7) + 1;
        continue;
    end
    nK = nK + 1;
    cand(nK, :) = caja;
end
if nK == 0
    return;
end

% 4) Orden: base más abajo primero; misma fila -> de derecha a izquierda --
c = cand(1:nK, :);
[~, ord] = sort(c(:, 4), 'descend');
c = c(ord, :);
i = 1;
while i <= nK
    j = i;
    while j < nK && (c(i, 4) - c(j + 1, 4)) <= p.tolFila
        j = j + 1;
    end
    if j > i
        bloque = c(i:j, :);
        [~, o2] = sort((bloque(:, 1) + bloque(:, 3)) / 2, 'descend');
        c(i:j, :) = bloque(o2, :);
    end
    i = j + 1;
end

nPiezas = min(nK, maxPiezas);
cajas(1:nPiezas, :) = c(1:nPiezas, :);
diag(1) = nPiezas;
end

% -------------------------------------------------------------------------
function s = seEnciman(a, b, pad)
s = a(1) - pad <= b(3) && b(1) - pad <= a(3) && ...
    a(2) - pad <= b(4) && b(2) - pad <= a(4);
end

function v = brilloInterior(suave, caja)
% Brillo medio de la mitad central de la caja.
bw = caja(3) - caja(1);
bh = caja(4) - caja(2);
x0 = round(caja(1) + bw / 4);  x1 = round(caja(3) - bw / 4);
y0 = round(caja(2) + bh / 4);  y1 = round(caja(4) - bh / 4);
if x1 < x0, x1 = x0; end
if y1 < y0, y1 = y0; end
bloque = suave(y0:y1, x0:x1);
v = sum(bloque(:)) / numel(bloque);
end

function v = relleno(suave, caja, umbral)
% Fracción de la caja con brillo > umbral (una ficha la llena casi toda).
bloque = suave(caja(2):caja(4), caja(1):caja(3));
v = sum(bloque(:) > umbral) / numel(bloque);
end

function v = brilloAnillo(suave, caja)
% Brillo medio de una franja de 8 px alrededor de la caja (separada 4 px).
[H, W] = size(suave);
ox0 = max(1, caja(1) - 12); ox1 = min(W, caja(3) + 12);
oy0 = max(1, caja(2) - 12); oy1 = min(H, caja(4) + 12);
ix0 = max(1, caja(1) - 4);  ix1 = min(W, caja(3) + 4);
iy0 = max(1, caja(2) - 4);  iy1 = min(H, caja(4) + 4);
ext = suave(oy0:oy1, ox0:ox1);
int = suave(iy0:iy1, ix0:ix1);
nAnillo = numel(ext) - numel(int);
if nAnillo <= 0
    v = 0;
else
    v = (sum(ext(:)) - sum(int(:))) / nAnillo;
end
end

% =========================================================================
function [med, rIzq, rDer] = medirPieza(suave, caja, p, nZ)
%MEDIRPIEZA  Recorta la ROI de una pieza y mide su silueta.
%   [med, rIzq, rDer] = medirPieza(suave, caja, p, nZ)
%     suave : imagen suavizada (salida de filtroBordes)
%     caja  : [x0 y0 x1 y1] de detectarPiezas
%     nZ    : número de alturas a muestrear para la reconstrucción
%
%   med = [x0 y0 x1 y1 cx cy ancho alto b HD xa ya xb yb]  (coordenadas de la imagen)
%     x0..y1 : bordes de la pieza (izquierdo, superior, derecho, inferior)
%     cx, cy : centro = (borde1 + borde2) / 2
%     ancho  : píxeles de borde izquierdo a borde derecho
%     alto   : píxeles contados en la columna central, del borde de abajo
%              al borde de arriba
%     b      : eje menor de la elipse de la cara (por la inclinación)
%     HD     : altura real estimada / diámetro
%     xa, ya : centro de la elipse de la cara de arriba
%     xb, yb : centro de la elipse de la cara de abajo (apoyada en la mesa)
%
%   rIzq, rDer : radio (en unidades del diámetro) de la mitad izquierda y
%                de la mitad derecha, a nZ alturas de la pared lateral,
%                de abajo (z = 0) hacia arriba (z = HD).

med  = zeros(1, 14);
rIzq = zeros(1, nZ);
rDer = zeros(1, nZ);

% ---- ROI: la caja del contorno + un margen --------------------------------
[H, W] = size(suave);
m = p.margenROI;
rx0 = max(1, round(caja(1) - m));  rx1 = min(W, round(caja(3) + m));
ry0 = max(1, round(caja(2) - m));  ry1 = min(H, round(caja(4) + m));
R = suave(ry0:ry1, rx0:rx1);
[nr, nc] = size(R);
if nr < 3 || nc < 3
    return;
end

% ---- Silueta: umbral a la mitad entre el fondo y la pieza ----------------
marco = [R(1, :)'; R(nr, :)'; R(:, 1); R(:, nc)];
fondo = median(marco);
v = sort(R(:));
pieza = v(max(1, round(0.90 * numel(v))));
T = 0.5 * (fondo + pieza);
M = R > T;

% ---- Bordes izquierdo y derecho en cada renglón ---------------------------
xl = zeros(nr, 1);
xr = zeros(nr, 1);
w  = zeros(nr, 1);
for r = 1:nr
    [s, e] = tramoPrincipal(M(r, :), p.huecoMax);
    if s > 0
        xl(r) = s;
        xr(r) = e;
        w(r)  = e - s + 1;
    end
end
[rT, rB] = tramoPrincipal(w >= 2, p.huecoMax);    % renglones de la pieza
if rT == 0
    return;
end

% Ancho de la pared: percentil 90 de los anchos (así una fibra o una mota
% de polvo pegada a la pieza en pocos renglones no lo infla).
ws = sort(w(rT:rB));
Wp = ws(max(1, round(0.90 * numel(ws))));
% Bordes izquierdo y derecho: mediana sobre los renglones de ancho completo
bufL = zeros(nr, 1);
bufR = zeros(nr, 1);
nPl = 0;
for r = rT:rB
    if w(r) >= 0.95 * Wp && w(r) <= 1.05 * Wp
        nPl = nPl + 1;
        bufL(nPl) = xl(r);
        bufR(nPl) = xr(r);
    end
end
if nPl == 0
    return;
end
xL = median(bufL(1:nPl));
xR = median(bufR(1:nPl));
ancho = xR - xL + 1;
if ancho < 3
    return;
end

% ---- Centro (división entre dos) y alto en la columna central -----------
cxR = (xL + xR) / 2;
c = min(max(round(cxR), 1), nc);
[tC, bC] = tramoPrincipal(M(:, c), p.huecoMax);
if tC == 0
    tC = rT;
    bC = rB;
end
alto = bC - tC + 1;
cyR = (tC + bC) / 2;

% ---- Elipses de la cara de arriba y de la cara de abajo ------------------
% Arriba y abajo la silueta es media elipse. Con t = renglones desde la
% punta, el ancho cumple  w(t)^2 = C + A*t + B*t^2  (una parábola):
%     centro de la elipse  tc   = -A / (2B)
%     ancho máximo^2       wm2  = C - A^2 / (4B)      (= (2a)^2)
%     semieje vertical     beta = sqrt(wm2 / -B)
% Se ajusta cada cara por separado con mínimos cuadrados; así no le afecta
% el perno de arriba ni que la pieza se vea inclinada por la perspectiva.
[bT, aT, xcT, ycT, okT] = ajustarElipse(w, xl, xr, tC, bC, Wp);
[bB, aB, xcB, ycB, okB] = ajustarElipse(w, xl, xr, bC, tC, Wp);
if okT && ~okB
    bB = bT; aB = aT; xcB = cxR; ycB = bC - bB;
elseif okB && ~okT
    bT = bB; aT = aB; xcT = cxR; ycT = tC + bT;
elseif ~okT && ~okB
    bT = 0; bB = 0; aT = ancho / 2; aB = ancho / 2;
    xcT = cxR; xcB = cxR; ycT = tC; ycB = bC;
end
b = min(bT + bB, alto);           % eje menor de la elipse (px)
diam = aT + aB;                   % diámetro de la pieza en la imagen (px)
if diam < 1
    diam = ancho;
end

% ---- Altura real / diámetro ----------------------------------------------
% sin(theta) = b / diam  (theta = ángulo de la cámara sobre la mesa)
% el eje de la pieza (de centro de elipse a centro de elipse) se ve
% acortado por cos(theta)
yTopC = ycT;                      % centro de la elipse de arriba
yBotC = ycB;                      % centro de la elipse de abajo
dy = max(yBotC - yTopC, 0);
dx = xcT - xcB;
L = sqrt(dx * dx + dy * dy);      % largo del eje en la imagen
sen  = min(b / diam, 0.99);
cosT = sqrt(1 - sen * sen);
HD = L / (diam * cosT);
cosInc = 1;                       % inclinación del eje en la foto
if L > 0
    cosInc = dy / L;
end

% ---- Perfil de cada mitad sobre la pared lateral -------------------------
% La pieza se divide por su eje: la mitad izquierda va de la orilla
% izquierda al eje y la derecha del eje a la orilla derecha.
for k = 1:nZ
    z = (k - 1) / max(nZ - 1, 1);
    r = round(yBotC - z * dy);
    r = min(max(r, tC), bC);
    if w(r) > 0
        if dy > 0
            xa = xcB + (yBotC - r) / dy * dx;     % eje en ese renglón
        else
            xa = xcB;
        end
        rIzq(k) = (xa - xl(r) + 0.5) * cosInc / diam;
        rDer(k) = (xr(r) - xa + 0.5) * cosInc / diam;
    end
end

% ---- A coordenadas de la imagen completa ---------------------------------
ox = rx0 - 1;
oy = ry0 - 1;
med = [ox + xL, oy + tC, ox + xR, oy + bC, ox + cxR, oy + cyR, ...
       ancho, alto, b, HD, ox + xcT, oy + yTopC, ox + xcB, oy + yBotC];
end

% -------------------------------------------------------------------------
function [s, e] = tramoPrincipal(v, hueco)
%TRAMOPRINCIPAL  Tramo más largo de valores verdaderos en el vector v,
%   extendido sobre huecos de hasta 'hueco' elementos (sombras pequeñas,
%   el perno de la pieza). Devuelve s = 0 si no hay ninguno.
n = numel(v);
s = 0;
e = 0;
mejor = 0;
ini = 0;
for i = 1:n
    if v(i)
        if ini == 0
            ini = i;
        end
        if i - ini + 1 > mejor
            mejor = i - ini + 1;
            s = ini;
            e = i;
        end
    else
        ini = 0;
    end
end
if mejor == 0
    return;
end
i = s - 1;
huecos = 0;
while i >= 1 && huecos <= hueco
    if v(i)
        s = i;
        huecos = 0;
    else
        huecos = huecos + 1;
    end
    i = i - 1;
end
i = e + 1;
huecos = 0;
while i <= n && huecos <= hueco
    if v(i)
        e = i;
        huecos = 0;
    else
        huecos = huecos + 1;
    end
    i = i + 1;
end
end

function [beta, a, xc, yc, ok] = ajustarElipse(w, xl, xr, r0, r1, Wp)
%AJUSTARELIPSE  Ajusta media elipse a la silueta empezando en la punta r0
%   y avanzando hacia r1. Devuelve el semieje vertical (beta), el
%   horizontal (a) y el centro de la elipse (xc, yc) en la ROI.
beta = 0;
a = 0;
xc = 0;
yc = r0;
ok = false;
paso = 1;
if r1 < r0
    paso = -1;
end
tc = 0;
limite = inf;
for pasada = 1:2
    M = zeros(3, 3);
    v = zeros(3, 1);
    n = 0;
    r = r0;
    while (r - r1) * paso <= 0
        t = abs(r - r0) + 0.5;
        if t > limite
            break;
        end
        q = w(r) / Wp;
        if pasada == 1 && q > 0.90
            break;
        end
        if q >= 0.20
            f = [1; t; t * t];
            M = M + f * f';
            v = v + f * (w(r) * w(r));
            n = n + 1;
        end
        r = r + paso;
    end
    if n < 6
        break;
    end
    c = M \ v;
    C = c(1); A = c(2); B = c(3);
    if ~(isfinite(A) && isfinite(B) && isfinite(C)) || B >= 0
        break;
    end
    tcN  = -A / (2 * B);
    wm2  = C - A * A / (4 * B);
    if wm2 <= 0 || tcN <= 0
        break;
    end
    tc   = tcN;
    beta = sqrt(wm2 / -B);
    a    = sqrt(wm2) / 2;
    ok   = true;
    limite = tc - 0.3 * beta;     % 2a pasada: el arco hasta 70 % de beta
end
if ~ok
    return;
end
yc = r0 + paso * (tc - 0.5);
% Centro horizontal: mediana de los centros de las cuerdas del arco
cs = zeros(numel(w), 1);
n = 0;
r = r0;
while (r - r1) * paso <= 0 && abs(r - r0) + 0.5 <= limite
    if w(r) >= 0.20 * Wp
        n = n + 1;
        cs(n) = 0.5 * (xl(r) + xr(r));
    end
    r = r + paso;
end
if n > 0
    xc = median(cs(1:n));
else
    ok = false;
end
end

% =========================================================================
function tipo = clasificarPieza(valor, p)
%CLASIFICARPIEZA  Devuelve 'G', 'M' o 'P' según los rangos de p.
%   tipo = clasificarPieza(valor, p)
%   valor está en las unidades de p.criterio (ver parametrosPiezas).
%   Si el valor cae fuera de todos los rangos se elige el rango más cercano.

rangos = [p.rangoP; p.rangoM; p.rangoG];
letras = 'PMG';
mejor = 1;
dMejor = inf;
for i = 1:3
    if valor >= rangos(i, 1) && valor <= rangos(i, 2)
        d = 0;
    else
        d = min(abs(valor - rangos(i, 1)), abs(valor - rangos(i, 2)));
    end
    if d < dMejor
        dMejor = d;
        mejor = i;
    end
end
tipo = letras(mejor);
end

