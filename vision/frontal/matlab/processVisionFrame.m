function [baseXY, headingDeg, baseValid, tokenXY, seated, exclusions] = ...
    processVisionFrame(rgb, ids, corners)
%#codegen
% CHANGED: ids/corners now come from the caller (OpenCV in C++, or
% readArucoMarker on the MATLAB desktop) instead of being detected here.
%   ids     : n-by-1 double
%   corners : 4-by-2-by-n double, 1-based pixel coords, corner order TL,TR,BR,BL

    [~, baseIDs, holderXY] = visionConfig();

    [baseXY, headingDeg, baseValid] = detectBases( ...
        ids, corners, size(rgb), baseIDs, holderXY);

    h = size(rgb,1);
    seated = false(numel(baseIDs),1);

    % keep the real tag outlines y reservar espacio para excluir hjolders
    nMarkers = size(corners,3);
    exclusions = zeros(4,2,nMarkers + numel(baseIDs));
    exclusions(:,:,1:nMarkers) = double(corners);
    nExclusions = nMarkers;

    % detectTokens expands each square by 1.35 internally.
    % resulting exclusion: 48 px del centro del holder
    halfWidth = 48 / 1.35;
    square = halfWidth * [-1 -1; 1 -1; 1 1; -1 1];

    for k = 1:numel(baseIDs)
        if ~baseValid(k)
            continue
        end

        x = baseXY(k,1) + 1;
        y = h - baseXY(k,2);

        nExclusions = nExclusions + 1;
        exclusions(:,:,nExclusions) = square + [x y];

        seated(k) = hasSeatedToken(rgb, x, y);
    end

    exclusions = exclusions(:,:,1:nExclusions);
    tokenXY = detectTokens(rgb, [50 110], exclusions, 12);
end

function occupied = hasSeatedToken(rgb, x, y)
    % light token face near the predicted holder center.
    radius = 30;
    minBrightness = 110;
    minLightFraction = 0.55;

    h = size(rgb,1);
    w = size(rgb,2);
    total = 0;
    light = 0;

    for col = max(1,ceil(x-radius)):min(w,floor(x+radius))
        for row = max(1,ceil(y-radius)):min(h,floor(y+radius))
            if (col-x)^2 + (row-y)^2 > radius^2
                continue
            end

            red = double(rgb(row,col,1));
            green = double(rgb(row,col,2));
            blue = double(rgb(row,col,3));
            high = max(red, max(green, blue));
            low = min(red, min(green, blue));

            total = total + 1;
            if high >= minBrightness && high-low <= 0.30*high
                light = light + 1;
            end
        end
    end

    occupied = total > 0 && light >= minLightFraction * total;
end
