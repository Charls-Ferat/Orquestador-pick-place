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
