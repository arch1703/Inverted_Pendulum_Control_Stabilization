m = 0.018;
l = 0.5;
g = 9.81;
b = 0.5;

lc = l/2;
I = (1/3)*m*l^2;

s = tf('s');

G = 1/(I*s^2 + b*s - m*g*lc);

sisotool(G);

%% 

dt = 0.01;
C_discrete = c2d(C, dt, 'tustin');

[num, den] = tfdata(C_discrete, 'v');
disp('Numerator (b): '); disp(num);
disp('Denominator (a): '); disp(den);