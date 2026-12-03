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
