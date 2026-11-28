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

% Finds the magnitude of the acceleration using x, y, z acceleration
Accel_Mag = ( (dataM(:,3).^2) + (dataM(:,4).^2) + (dataM(:,5).^2) ).^(1/2);

% Finds the magnitude of gyro using x, y, z gyro
Gyro_Mag = ( (dataM(:,6).^2) + (dataM(:,7).^2) + (dataM(:,8).^2) ).^(1/2);

plot(dataM(:,2), Accel_Mag, DisplayName='Acceleration Magnitude')
hold on
plot(dataM(:,2), dataM(:,3), DisplayName='X Acceleration')
plot(dataM(:,2), dataM(:,4), DisplayName='Y Acceleration')
plot(dataM(:,2), dataM(:,5), DisplayName='Z Acceleration')

legend