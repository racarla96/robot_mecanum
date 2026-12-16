function startup_mecanum()
%STARTUP_MECANUM  Añade lib/ al path (y carga paquetes si se ejecuta en Octave).
here = fileparts(mfilename('fullpath'));
addpath(here);
if exist('OCTAVE_VERSION', 'builtin')
    pkg load control; pkg load optim;
end
end
