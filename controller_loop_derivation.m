close, clear, clc;

M = 1.0;  % Cart mass (kg)
m = 0.1;  % Pendulum mass (kg)
l = 0.75; % Pendulum length (m)
g = 9.81; % Acceleration due to gravity (m/s^2)

A = [0 1 0 0; 0 0 (m*g)/M 0; 0 0 0 1; 0 0 -g*(M+m)/(M*l) 0];
B = [0; 1/M; 0; -1/(M*l)];
C = [0 0 1 0];
D = 0;

sys = ss(A, B, C, D);
P = tf(sys);

figure;
bode(P);
title('Bode plot of inverted pendulum (ss)');
grid on;

[GM, PM, WG, WP] = margin(P);
fprintf('Plant: PM = %.2f deg, GM = %.2f (%.2f dB)\n', PM, GM, 20*log10(GM));

wgrid = logspace(-2, 2, 2000);
[mag, ph, w] = bode(P, wgrid);
mag = squeeze(mag);
magdb = 20*log10(mag);
[~, idx] = min(abs(magdb-0));
wc_est = w(idx);
if isempty(WG) || WG(1)==0
    wc = wc_est;
else
    wc = WG(1);
end
fprintf('Using wc = %.4g rad/s for design.\n', wc);

PM_des = 60; % Desired Phase Margin (deg)
safety_deg = 6;
phi_add = PM_des - PM + safety_deg;
phi_req = max(5, min(phi_add, 45));
fprintf('Phase boost requested = %.2f deg (clamped to %.2f deg)\n', phi_add, phi_req);

phi = deg2rad(phi_req);
alpha = (1-sin(phi)) / (1+sin(phi));
tau = 1 / (wc * sqrt(alpha));

s = tf('s');
C_lead = (1+tau*s) / (1+alpha*tau*s);

w_boost = 1 / (tau*sqrt(alpha));
fprintf('Lead design: alpha = %.4f, tau = %.4f, w_boost ≈ %.4g rad/s\n', alpha, tau, w_boost);

useIntegrator = true;
if useIntegrator
    Ti = 1/(wc/10);
    C_int = 1 + 1/(Ti*s);
    fprintf('Integrator/PI added with Ti = %.4g (zero at %.4g rad/s)\n', Ti, 1/Ti);
else
    C_int = 1;
end

C_cand = C_lead * C_int;

K_grid = logspace(-2, 3, 200);
bestK = NaN;
bestPM = -Inf;
bestWC = NaN;
for Ki = K_grid
    L = Ki * C_cand * P; % Open Loop
    [gmi, pmi, wg, wp] = margin(L);
    if isempty(pmi)
        continue;
    end
    thisPM = pmi(1);
    if thisPM >= PM_des && thisPm > bestPM
        bestPM = thisPM;
        bestK = Ki;
        bestWC = wg(1);
    elseif thisPM > bestPM
        bestPM = thisPM;
        bestK = Ki;
        bestWC = wg(1);
    end
end

if isnan(bestK)
    warning('No K in the search grid produced a finite phase margin. Try expanding K_grid or adjust lead/integrator design.');
    bestK = 1;
end

fprintf('Selected K = %.4g producing PM ≈ %.2f deg at wc ≈ %.4g rad/s\n', bestK, bestPM, bestWC);

C = bestK * C_cand;

L = C * P;
[GM_new,PM_new,WG_new,WP_new] = margin(L);
fprintf('Final loop margins: PM = %.2f deg, GM = %.2f dB, wc = %.4g rad/s\n', PM_new, 20*log10(GM_new), WG_new(1));

figure;
margin(L);
title('Open-loop L(s) = C(s)P(s) with designed controller');

T = feedback(L,1);
figure; 
step(T,0:0.01:5);
title('Closed-loop Step Response (theta)'); grid on;

S = feedback(1,L);
figure; 
bode(S,{1e-2,1e2}); grid on; title('Sensitivity S');

figure; 
pzplot(C); 
title('Controller poles & zeros');

disp('Closed-loop poles:'); 
disp(pole(T));

figure;
bode(T);
grid on;