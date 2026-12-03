function [s, e] = tramoPrincipal(v, hueco)
%TRAMOPRINCIPAL  Tramo más largo de valores verdaderos en el vector v,
%   extendido sobre huecos de hasta 'hueco' elementos (sombras pequeñas,
%   el perno de la pieza). Devuelve s = 0 si no hay ninguno.
n = numel(v);
s = 0;
e = 0;
mejor = 0;
ini = 0;
for i = 1:n
    if v(i)
        if ini == 0
            ini = i;
        end
        if i - ini + 1 > mejor
            mejor = i - ini + 1;
            s = ini;
            e = i;
        end
    else
        ini = 0;
    end
end
if mejor == 0
    return;
end
i = s - 1;
huecos = 0;
while i >= 1 && huecos <= hueco
    if v(i)
        s = i;
        huecos = 0;
    else
        huecos = huecos + 1;
    end
    i = i - 1;
end
i = e + 1;
huecos = 0;
while i <= n && huecos <= hueco
    if v(i)
        e = i;
        huecos = 0;
    else
        huecos = huecos + 1;
    end
    i = i + 1;
end
end
