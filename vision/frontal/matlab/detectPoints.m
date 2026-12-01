function [pointsXY, valid] = detectPoints(ids, corners, frameSize, pointIDs)
% Localiza los centros de los ArUco fijos del área de trabajo.
% Cada fila corresponde al mismo ID en pointIDs.
% Los centros salen en pixeles con origen abajo a la izquierda.

    n = numel(pointIDs);
    h = frameSize(1);
    w = frameSize(2);
    pointsXY = nan(n, 2);
    valid = false(n, 1);

    for k = 1:n
        % id define la fila, aunque MATLAB encuentre los tags en otro orden
        matches = find(ids == pointIDs(k));
        if numel(matches) ~= 1
            continue
        end

        p = double(corners(:,:,matches(1)));

        % El centro del tag es donde se cruzan sus dos diagonales
        % Esto funciona aunque el cuadrado se vea inclinado por perspectiva
        first = p(3,:) - p(1,:);
        second = p(4,:) - p(2,:);
        delta = p(2,:) - p(1,:);

        denominator = first(1)*second(2) - first(2)*second(1);
        scale = hypot(first(1), first(2)) * hypot(second(1), second(2));

        % Evita dividir entre cero si las diagonales son casi paralelas.
        if scale == 0 || abs(denominator) <= 1e-10 * scale
            continue
        end

        % How far along the first diagonal is the intersection?
        fraction = (delta(1)*second(2) - delta(2)*second(1)) / denominator;
        center = p(1,:) + fraction * first;

        if ~all(isfinite(center)) || ...
                center(1) < 1 || center(1) > w || ...
                center(2) < 1 || center(2) > h
            continue
        end

        pointsXY(k,:) = [center(1)-1, h-center(2)];
        valid(k) = true;
    end
end