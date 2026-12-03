function v = relleno(suave, caja, umbral)
% Fracción de la caja con brillo > umbral (una ficha la llena casi toda).
bloque = suave(caja(2):caja(4), caja(1):caja(3));
v = sum(bloque(:) > umbral) / numel(bloque);
end
