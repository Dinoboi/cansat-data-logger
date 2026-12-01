clear; clc;
format short g

% Import data from log.csv created from data logger 
data = readtable("log.csv");



% Change the column names for each variable
data.Properties.VariableNames = {'Run #', 'Time (s)', 'accelx (m/s^2)', ...
    'accely (m/s^2)', 'accelz (m/s^2)', 'gyrox (rad/s)', 'gyroy (rad/s)', ...
    'gyroz (rad/s)', 'Temp (°C)', 'Humidity (%)', 'Pressure (hPa)', ...
    'Approx Altitude (m)'};

% Convert time stamps from ms to s
data(:,"Time (s)") = data(:,"Time (s)")./1000;

% Convert table into matrix for easier manipulation
dataM = table2array(data);

% Time Column
t = dataM(:,2);
alt = dataM(:,12);

% Finds the magnitude of the acceleration using x, y, z acceleration
Accel_Mag = ( (dataM(:,3).^2) + (dataM(:,4).^2) + (dataM(:,5).^2) ).^(1/2);

% Finds the magnitude of gyro using x, y, z gyro
Gyro_Mag = ( (dataM(:,6).^2) + (dataM(:,7).^2) + (dataM(:,8).^2) ).^(1/2);

% Altitude vs Time
plot(t, dataM(:,12), DisplayName='Approx. Altitude')
xlabel('Time (s)')
ylabel('Approx. Altitude')
title('Altitude (m) vs Time (s)')
legend

% Temperature and Pressure vs Time
figure;
yyaxis left
plot(t, dataM(:,9), 'b-', DisplayName='Temperature (°C)')
xlabel('Time (s)')
ylabel('Temperature (°C)')

yyaxis right
plot(t, dataM(:,11), 'r-', DisplayName='Pressure (hPa)')
ylabel('Pressure (hPa)')
legend
title('Temperature (°C) and Pressure (hPa) vs Time (s)')

% Accelerations vs Time
figure;
plot(t, Accel_Mag, DisplayName='Acceleration Magnitude')
hold on
plot(t, dataM(:,3), DisplayName='X Acceleration')
plot(t, dataM(:,4), DisplayName='Y Acceleration')
plot(t, dataM(:,5), DisplayName='Z Acceleration')
xlabel('Time (s)')
ylabel('Acceleration (m/s^2)')
title('Acceleration (m/s^2) vs Time (s)')
legend
hold off

%
alt_clean = movmedian(alt,5);
alt_smooth = movmean(alt_clean, 200);
noise = alt_clean - alt_smooth;

fprintf('Noise std: %.3f m\n', std(noise));

figure;
subplot(3,1,1); plot(t/3600, alt)        
title('Raw')   
ylabel('m')
subplot(3,1,2); plot(t/3600, alt_smooth)
title('Drift')
ylabel('m')
subplot(3,1,3); plot(t/3600, noise)
title('Noise')
ylabel('m')
xlabel('Hours')

figure
histogram(noise, 50); title('Noise distribution')

dt = diff(t);
fprintf('Mean dt: %.3f s, rate: %.2f Hz\n', mean(dt), 1/mean(dt));