m = 0.1;
l = 0.1;
g = 9.81;

lc = l/2;
I = (1/3)*m*l^2;

s = tf('s');
G = 1/(I*s^2 - m*g*lc);

omega_u = sqrt(m*g*lc / I);
fprintf('Unstable pole magnitude (rad/s): %.4f\n', omega_u);

% target crossover frequency: Set to where L(s) crosses 0 db line, can be
% shifted left to made faster by adding zeros
wc = 3.5 * omega_u;

% lead poles/zeros
z_lead = wc/3;
p_lead = wc*3;
w_hf = 10*wc;

C_int = 1/s;
C_lead = (s/z_lead + 1)*(s/p_lead + 1);
C_hf = 1/(s/w_hf + 1);

C_nogain = C_int * C_lead * C_hf;

[mag, ph] = bode(C_nogain * G, wc);
mag = mag(:);
K = 1/mag

C = K * C_nogain

L = C * G;
T = feedback(L, 1);

figure;
title('Open Loop Bode Plot');
bode(L);
grid on;

[GM, PM, Wcg, Wcp] = margin(L);
fprintf('Gain margin (dB): %.2f, Phase margin (deg): %.2f\n',20*log10(GM), PM);
fprintf('Gain crossover (rad/s): %.4f, Phase crossover (rad/s): %.4f\n', Wcg, Wcp);

figure;
title('Closed Loop Step Response');
step(T);
grid on;

figure;
title('Closed Loop Pole Zero Map');
pzmap(T);
grid on;

disp('Controller C(s):');
C

S = feedback(1, L);
figure;
title('Senstivity');
bode(S);
grid on;

figure;
title('Complementary Senstivity');
bode(T);
grid on;

% set zpk style controller starting with C(s) = 1, then C = zpk([zeros],
% [poles], gain), run loop and stop when stable
C_zpk = zpk(-0.01, [0, -0.1], 1);
L_zpk = G*C_zpk;

T = feedback(L_zpk, 1);
figure;
step(T); grid on;
%gm above 2db, pm above 30deg

nyquist(L_zpk); grid on;