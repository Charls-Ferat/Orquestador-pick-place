function orden = ordenarPorFilas(abajo, cx, n, tol)
% Igual que orderByRows del C++: ordena por "abajo" de mayor a menor, agrupa
% en una fila lo que esté a <= tol px de la primera pieza de la fila y ordena
% cada fila por cx de mayor a menor: primero la de la derecha (sort es estable).
orden = (1:16)';
if n < 1
    return;
end
[~, o] = sort(abajo(1:n), 'descend');
i = 1;
while i <= n
    j = i;
    while j < n && abs(abajo(o(j + 1)) - abajo(o(i))) <= tol
        j = j + 1;
    end
    fila = o(i:j);
    [~, o2] = sort(cx(fila), 'descend');
    o(i:j) = fila(o2);
    i = j + 1;
end
orden(1:n) = o;
end
