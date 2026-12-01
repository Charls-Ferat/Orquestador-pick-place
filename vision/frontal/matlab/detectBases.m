function [baseXY, headingDeg, valid] = detectBases(ids, corners, frameSize, baseIDs, holderXY)
%DETECTBASES Locate blue holder centers from their attached ArUco tags.
% holderXY contains one [x y] offset per base ID, in tag-width units.
% outputs: pixels measured from the bottom-left of the image.

    n = numel(baseIDs);
    assert(isequal(size(holderXY), [n 2]), ...
        'holderXY must have one [x y] row per base ID.');

    h = frameSize(1);
    w = frameSize(2);

    baseXY = nan(n, 2);
    headingDeg = nan(n, 1);
    valid = false(n, 1);

    % use the same reference square when measuring holderXY.
    tagSquare = [-0.5 -0.5; 0.5 -0.5; 0.5 0.5; -0.5 0.5];

    for k = 1:n
        matches = find(ids == baseIDs(k));
        offset = holderXY(k,:);
        if numel(matches) ~= 1 || any(~isfinite(offset))
            continue
        end

        p = double(corners(:,:,matches(1)));
        if any(~isfinite(p(:)))
            continue
        end

        % four corners forming un cuadrilatero convexo
        edges = p([2 3 4 1],:) - p;
        nextEdges = edges([2 3 4 1],:);
        turns = edges(:,1).*nextEdges(:,2) - edges(:,2).*nextEdges(:,1);
        edgeScale = max(abs(edges(:)));
        turnTolerance = 1e-10 * edgeScale^2;
        if ~(all(turns > turnTolerance) || all(turns < -turnTolerance))
            continue
        end

        tagToImage = fitgeotform2d(tagSquare, p, 'projective');
        projected = transformPointsForward(tagToImage, ...
            [offset; 0 0; 0.25 0]);

        center = projected(1,:);
        if any(~isfinite(projected(:))) || ...
                center(1) < 1 || center(1) > w || ...
                center(2) < 1 || center(2) > h
            continue
        end

        % Heading: tag's local +x direction as seen in the image.
        direction = projected(3,:) - projected(2,:);
        if all(direction == 0)
            continue
        end

        baseXY(k,:) = [center(1)-1, h-center(2)];
        headingDeg(k) = atan2d(-direction(2), direction(1));
        valid(k) = true;
    end
end