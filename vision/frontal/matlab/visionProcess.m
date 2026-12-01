function [baseXY, headingDeg, baseValid, tokenXY, seated] = ...
    visionProcess(buf, ids, corners, count)
%VISIONPROCESS C entry point: bases, seated flags and white token for one frame.
%
% INPUTS
%   buf     uint8  [3 x 1920 x 1080]  row-major interleaved RGB image in C
%   ids     double [64 x 1]           marker IDs (only the first `count` used)
%   corners double [4 x 2 x 64]       corners of each marker, [x y] per row,
%                                     order TL,TR,BR,BL, 1-BASED pixel coords
%   count   double scalar             number of valid markers (0..64)
%
% OUTPUTS (column-major in C)
%   baseXY     3x2 double   holder centers, pixels, origin bottom-left
%   headingDeg 3x1 double   degrees CCW (y up)
%   baseValid  3x1 logical
%   tokenXY    1x2 double   [NaN NaN] when no token is found
%   seated     3x1 logical
%#codegen
    n = min(max(floor(count), 0), 64);
    idv = ids(1:n);
    idv = idv(:);
    cor = corners(:,:,1:n);

    rgb = permute(buf, [3 2 1]);   % [3 W H] -> [H W 3]
    [baseXY, headingDeg, baseValid, tokenXY, seated, ~] = ...
        processVisionFrame(rgb, idv, cor);
end
