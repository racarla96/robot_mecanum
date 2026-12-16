function p = prctile_simple(x, q)
%PRCTILE_SIMPLE  Percentil q (0..100) sin Statistics Toolbox.
x = sort(x(:)); n = numel(x);
p = x(max(1, min(n, ceil(q/100*n))));
end
