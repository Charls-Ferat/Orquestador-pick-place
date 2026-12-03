function g = aGris(rgb)
% La misma conversión a gris del flujo de MATLAB (ejecutarPiezas).
g = uint8(0.2989 * double(rgb(:, :, 1)) + 0.5870 * double(rgb(:, :, 2)) + ...
          0.1140 * double(rgb(:, :, 3)));
end
