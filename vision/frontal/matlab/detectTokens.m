function tokenXY = detectTokens(rgb, radiusRangePx, corners, rowTolerancePx)
%DETECTTOKENS Return one white token center in bottom-left image pixels.
% rgb is a uint8 RGB image. No detection is returned as [NaN NaN].

    assert(isa(rgb, 'uint8') && size(rgb,3) == 3, ...
        'rgb must be a uint8 RGB image.');
    assert(isscalar(rowTolerancePx) && isfinite(rowTolerancePx) ...
        && rowTolerancePx >= 0, 'rowTolerancePx must be nonnegative.');

    tokenXY = [NaN NaN];
    h = size(rgb,1);
    w = size(rgb,2);

    % imfindcircles returns stronger fits first.
    [centers, radii] = imfindcircles(rgb(:,:,3), radiusRangePx, ...
        'ObjectPolarity', 'bright', 'Sensitivity', 0.95);

    % Expand each tag once before checking circle centers.
    markerPolygons = double(corners);
    for m = 1:size(markerPolygons,3)
        p = markerPolygons(:,:,m);
        middle = mean(p,1);
        markerPolygons(:,:,m) = middle + 1.35 * (p - middle);
    end

    accepted = zeros(size(centers,1),1);
    nAccepted = 0;
    bottomRow = -Inf;

    for k = 1:size(centers,1)
        x = centers(k,1);
        y = centers(k,2);
        r = radii(k);

        if x-r < 1 || x+r > w || y-r < 1 || y+r > h
            continue
        end

        onMarker = false;
        for m = 1:size(markerPolygons,3)
            p = markerPolygons(:,:,m);
            if inpolygon(x, y, p(:,1), p(:,2))
                onMarker = true;
                break
            end
        end
        if onMarker
            continue
        end

        % stronger fit cuando haya dos circulos pal mismo token
        duplicate = false;
        for j = 1:nAccepted
            earlier = accepted(j);
            distance = hypot(centers(earlier,1)-x, centers(earlier,2)-y);
            if distance < 0.55 * min(radii(earlier), r)
                duplicate = true;
                break
            end
        end
        if duplicate || ~hasWhiteInterior(rgb, x, y, r)
            continue
        end

        nAccepted = nAccepted + 1;
        accepted(nAccepted) = k;
        bottomRow = max(bottomRow, y);
    end

    % image rows increase downward. rightmost primero!!
    % within rowTolerancePx of the bottommost accepted center.
    best = 0;
    bestX = -Inf;
    for j = 1:nAccepted
        k = accepted(j);
        if centers(k,2) >= bottomRow-rowTolerancePx && centers(k,1) > bestX
            best = k;
            bestX = centers(k,1);
        end
    end

    if best ~= 0
        tokenXY = [centers(best,1)-1, h-centers(best,2)];
    end
end

function isWhite = hasWhiteInterior(rgb, x, y, radius)
    inner = 0.72 * radius;
    innerSquared = inner^2;
    totalPixels = 0;
    whitePixels = 0;

    for col = ceil(x-inner):floor(x+inner)
        dxSquared = (col-x)^2;
        for row = ceil(y-inner):floor(y+inner)
            if dxSquared + (row-y)^2 > innerSquared
                continue
            end

            red = double(rgb(row,col,1));
            green = double(rgb(row,col,2));
            blue = double(rgb(row,col,3));
            high = max(red, max(green, blue));
            low = min(red, min(green, blue));

            totalPixels = totalPixels + 1;
            if high >= 110 && high-low <= 0.46*high && blue >= red-18 % <-------------- change brightness and hue AQUIIIIIIIIII ----------------------
                whitePixels = whitePixels + 1;
            end
        end
    end

    isWhite = totalPixels > 0 && whitePixels >= 0.65 * totalPixels;
end