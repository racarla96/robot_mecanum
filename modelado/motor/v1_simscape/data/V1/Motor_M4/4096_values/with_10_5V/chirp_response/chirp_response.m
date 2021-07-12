close all;
clear all;

% https://es.mathworks.com/matlabcentral/answers/491112-find-transfer-function-of-input-and-output-signals-and-then-perform-an-fft

load('chirp_response.mat')

torg = time/1000;                                                      % Time Vector
inp = in;                                                       % Input Vector
out = out;                                                       % Output Vector

[Tu,~,idx] = unique(torg);                                          % Unique Times & Index
inpm = accumarray(idx, inp, [], @mean);                             % Input Vector (Means Of Duplicates)
outm = accumarray(idx, out, [], @mean);                             % Output Vector (Means Of Duplicates)
treg = linspace(min(Tu), max(Tu), numel(Tu)).' - min(Tu);           % Uniform Time Vector (Corrected To Begin At Zero)
Ts = mean(diff(treg));                                              % Sampling Interval
Fs = 1/Ts;                                                          % Sampling Frequency
inpr = interp1(Tu-min(Tu), inpm, treg);                             % Interpolated Input Data (To ‘treg’)
outr = interp1(Tu-min(Tu), outm, treg);                             % Interpolated Output Data (To ‘treg’)
L = numel(treg);
figure
plot(treg, inpr,    treg, outr)
grid
xlabel('Time')
ylabel('Amplitude')
legend('Input', 'Output')
Fn = Fs/2;
inprm = inpr-mean(inpr);
outrm = outr-mean(outr);
FTinpr = fft(inprm)/L;                                              % Fourier Transform Of Mean-Corrected Data
FToutr = fft(outrm)/L;                                              % Fourier Transform Of Mean-Corrected Data
Fv = linspace(0, 1, fix(L/2)+1)*Fn;                                 % Frequency Vector (One-Sided)
Iv = 1:numel(Fv);                                                   % Index Vector
figure
subplot(3,1,1)
plot(Fv, abs(FTinpr(Iv))*2)
grid
title('Input Spectrum')
subplot(3,1,2)
plot(Fv, abs(FToutr(Iv))*2)
grid
title('Output Spectrum')
subplot(3,1,3)
plot(Fv, abs(FToutr(Iv)./FTinpr(Iv)))
smf = sgolayfilt(abs(FToutr(Iv)./FTinpr(Iv)), 3, 75);
hold on
plot(Fv, smf, 'LineWidth',2)
hold off
grid
title('Transfer Function Spectrum')
legend('Original','Savitzsky-Golay Filtered')
dm = iddata(outm, inpm, Ts);                                        % Create ‘iddata’ Object
sys = tfest(dm, 2);
figure
bodeplot(sys);
grid

figure
pzmap(sys)