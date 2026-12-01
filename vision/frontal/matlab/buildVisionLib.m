function buildVisionLib(outDir)
%BUILDVISIONLIB Generate portable C sources (no OpenCV, no toolbox runtime).
    if nargin < 1
        outDir = fullfile(pwd, 'codegen', 'lib', 'visionlib');
    end

    H = 1080;  W = 1920;

    cfg = coder.config('lib', 'ecoder', true);
    cfg.TargetLang = 'C';
    cfg.GenCodeOnly = true;
    cfg.GenerateExampleMain = 'DoNotGenerate';
    cfg.GenerateReport = true;
    cfg.EnableOpenMP = false;
    cfg.UsePrecompiledLibraries = 'avoid';
    cfg.SupportNonFinite = true;
    cfg.HardwareImplementation.ProdHWDeviceType   = 'ARM Compatible->ARM 64-bit (LP64)';
    cfg.HardwareImplementation.TargetHWDeviceType = 'ARM Compatible->ARM 64-bit (LP64)';

    imgT     = coder.typeof(uint8(0), [3 W H]);   % interleaved RGB
    idsT     = coder.typeof(0, [64 1]);
    cornersT = coder.typeof(0, [4 2 64]);
    countT   = 0;                                 % double scalar

    codegen('-config', cfg, ...
        'visionProcess', '-args', {imgT, idsT, cornersT, countT}, ...
        'visionPoints',  '-args', {idsT, cornersT, countT}, ...
        '-o', 'visionlib', '-d', outDir, '-report');
end
