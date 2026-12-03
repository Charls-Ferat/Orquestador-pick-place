function s = seEnciman(a, b, pad)
s = a(1) - pad <= b(3) && b(1) - pad <= a(3) && ...
    a(2) - pad <= b(4) && b(2) - pad <= a(4);
end
