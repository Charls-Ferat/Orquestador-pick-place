function tipo = clasificarPieza(valor, p)
%CLASIFICARPIEZA  Devuelve 'G', 'M' o 'P' según los rangos de p.
%   tipo = clasificarPieza(valor, p)
%   valor está en las unidades de p.criterio (ver parametrosPiezas).
%   Si el valor cae fuera de todos los rangos se elige el rango más cercano.

rangos = [p.rangoP; p.rangoM; p.rangoG];
letras = 'PMG';
mejor = 1;
dMejor = inf;
for i = 1:3
    if valor >= rangos(i, 1) && valor <= rangos(i, 2)
        d = 0;
    else
        d = min(abs(valor - rangos(i, 1)), abs(valor - rangos(i, 2)));
    end
    if d < dMejor
        dMejor = d;
        mejor = i;
    end
end
tipo = letras(mejor);
end
