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
