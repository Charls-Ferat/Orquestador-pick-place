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
