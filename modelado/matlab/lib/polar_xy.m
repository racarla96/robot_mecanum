function h = polar_xy(phi, rho, varargin)
%POLAR_XY  Curva polar dibujada en ejes cartesianos (compatible MATLAB/Octave).
h = plot(rho.*cos(phi), rho.*sin(phi), varargin{:});
end
