function [nu, info] = filtro_cbf(pose, nominal, Cf)
%FILTRO_CBF  Aplica el filtro de seguridad CBF (ctrl_clf_cbf, modo 'filtro') a un controlador nominal.
%   nominal(pose) devuelve [nu_nom, info] con info.v la velocidad en el mundo.
[~, in] = nominal(pose);
Cf.v_nom = in.v;
[nu, info] = ctrl_clf_cbf(pose, Cf);
if isfield(in, 'V'), info.V = in.V; end
end
