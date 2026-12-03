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
