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
