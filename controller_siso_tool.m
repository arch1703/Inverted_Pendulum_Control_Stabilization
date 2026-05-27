M = 1.0;  % Cart mass (kg)
m = 0.1;  % Pend mass (kg)
l = 0.75; % Pend length (m)
g = 9.81; % Accln due to gravity

A = [0 1 0 0; 0 0 (m*g)/M 0; 0 0 0 1; 0 0 -g*(m+M)/(M*l) 0];
B = [0; 1/M; 0; -1/(M*l)];
C = [0 0 1 0];
D = 0;

sys = ss(A, B, C, D);
P = tf(sys);

sisotool(P)