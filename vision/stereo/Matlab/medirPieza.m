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
