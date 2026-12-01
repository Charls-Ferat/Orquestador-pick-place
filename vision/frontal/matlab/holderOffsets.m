% Run once only

dictionary = 'DICT_4X4_1000';
pointIDs = [85; 86; 87; 89; 90; 91];

% Image coordinates [column, row], with row increasing downward.
% approximate centers -> (big) ; (medium) ; (small) in 'bases_aligned.jpg'
openingCenters = [430 419; 424 632; 411 856]; % <-------- HARDCODEAMOS OFFSETS AQUIIIIIIII --------------------------------------------------------

outputFile = 'visionConfig.m';
assert(~isfile(outputFile), 'visionConfig.m already exists. Review it before replacing the offsets.');

rgb = imread('bases_aligned.jpg');
assert(size(rgb,1) == 1080 && size(rgb,2) == 1920, 'These opening coordinates assume the original 1920-by-1080 image.');

[ids, corners] = readArucoMarker(rgb, dictionary);

baseMarkerIndices = find(~ismember(ids(:), pointIDs));
assert(numel(baseMarkerIndices) == 3 && ...
    numel(unique(ids(baseMarkerIndices))) == 3, ...
    'Expected exactly three distinct base tags in the aligned photo.');

% match the three base tags to the opening centers de arriba a abajo -> (big),(medium),(small)
tagRows = reshape(mean(corners(:,2,baseMarkerIndices),1), [], 1);
[~, topToBottom] = sort(tagRows);
baseMarkerIndices = baseMarkerIndices(topToBottom);
baseIDs = double(reshape(ids(baseMarkerIndices), [], 1));

% same reference corner order as detectBases.m
tagSquare = [-0.5 -0.5;
    0.5 -0.5;
    0.5  0.5;
    -0.5  0.5];

holderXY = zeros(3,2);
for k = 1:3
    p = double(corners(:,:,baseMarkerIndices(k)));
    tagToImage = fitgeotform2d(tagSquare, p, 'projective');
    holderXY(k,:) = transformPointsInverse(tagToImage, openingCenters(k,:));
end
assert(all(isfinite(holderXY(:))), 'At least one offset is invalid.');

fileID = fopen(outputFile, 'wt');
assert(fileID >= 0, 'Could not create visionConfig.m.');
fprintf(fileID, 'function [dictionary, baseIDs, holderXY] = visionConfig()\n');
fprintf(fileID, '%% Fixed settings measured from bases_aligned.jpg.\n');
fprintf(fileID, '    dictionary = ''%s'';\n', dictionary);
fprintf(fileID, '    baseIDs = %s;\n', mat2str(baseIDs));
fprintf(fileID, '    holderXY = %s;\n', mat2str(holderXY, 12));
fprintf(fileID, 'end\n');
fclose(fileID);

disp(table(baseIDs, openingCenters, holderXY, ...
    'VariableNames', {'BaseID', 'OpeningCenterInImage', 'OffsetInTagWidths'}));