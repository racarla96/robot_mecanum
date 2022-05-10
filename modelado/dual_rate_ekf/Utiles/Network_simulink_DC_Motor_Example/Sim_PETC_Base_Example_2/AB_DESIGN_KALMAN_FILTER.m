%% DESIGN A KALMAN FILTER
% https://es.mathworks.com/help/control/ref/ss.kalman.html

PLANT = ss(A, B, C, D, -1);
PLANT.InputName = 'un';
PLANT.OutputName = 'yt';
SUM = sumblk('un = u + w');
SYS = connect(PLANT, SUM, {'u','w'}, 'yt');

Q = 1;
R = 1;
N = 0;

[kalmf,L,P] = kalman(sys,Q,R,N);
size(kalmf)