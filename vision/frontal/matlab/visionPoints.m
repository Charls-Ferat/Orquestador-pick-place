function [pointsXY, pointsValid] = visionPoints(ids, corners, count)
%VISIONPOINTS C entry point: centers of the fixed workspace ArUco tags.
%
% INPUTS  (same marker format as visionProcess; no image needed)
%   ids     double [64 x 1]
%   corners double [4 x 2 x 64]   1-based pixel coords, TL,TR,BR,BL
%   count   double scalar
%
% OUTPUTS
%   pointsXY    6x2 double   centers, pixels, origin bottom-left
%   pointsValid 6x1 logical
% Rows follow pointIDs = [85 86 87 89 90 91]; frame assumed 1920x1080.
%#codegen
    pointIDs = [85; 86; 87; 89; 90; 91];
    n = min(max(floor(count), 0), 64);
    idv = ids(1:n);
    idv = idv(:);
    cor = corners(:,:,1:n);

    [pointsXY, pointsValid] = detectPoints(idv, cor, [1080 1920], pointIDs);
end
