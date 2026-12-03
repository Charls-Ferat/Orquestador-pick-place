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
