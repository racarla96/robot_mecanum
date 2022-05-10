close all;
load('exp.mat')

ID = 2;
figure; hold on;
plot(exp_EC.Time, exp_EC.Data(:,ID))
plot(exp_EC.Time, exp_SM.Data(:,ID))
plot(exp_EC.Time, exp_SM2.Data(:,ID))
plot(exp_EC.Time, exp_SS.Data(:,ID))
legend("EC","SM","SM2","SS");

ID = 3;
figure; hold on;
plot(exp_EC.Time, exp_EC.Data(:,ID))
plot(exp_EC.Time, exp_SM.Data(:,ID))
plot(exp_EC.Time, exp_SM2.Data(:,ID))
plot(exp_EC.Time, exp_SS.Data(:,ID))
legend("EC","SM","SM2","SS");

ID = 4;
figure; hold on;
plot(exp_EC.Time, exp_EC.Data(:,ID))
plot(exp_EC.Time, exp_SM.Data(:,ID))
plot(exp_EC.Time, exp_SM2.Data(:,ID))
plot(exp_EC.Time, exp_SS.Data(:,ID))
legend("EC","SM","SM2","SS");
