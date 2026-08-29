#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <Arduino.h>
#include "FS.h"
#include "SD.h"
#include "SPI.h"

Adafruit_MPU6050 mpu;
Adafruit_BME280 bme;

// SD card logic adapted from ESP32 SD example sketch,
// Arduino IDE File > Examples > SD (esp32) > SD_test
// Sensor logic adapted from Adafruit BME280 and MPU6050 library example sketches
// Arduino IDE File > Examples > Adafruit BME260 or Adafruit MPU6050 > test

void readFile(fs::FS &fs, const char *path) {
  Serial.printf("Reading file: %s\n", path);

  File file = fs.open(path);
  if (!file) {
    Serial.println("Failed to open file for reading");
    return;
  }

  Serial.print("Read from file: ");
  while (file.available()) {
    Serial.write(file.read());
  }
  file.close();
}

void writeFile(fs::FS &fs, const char *path, const char *message) {
  Serial.printf("Writing file: %s\n", path);

  File file = fs.open(path, FILE_WRITE);
  if (!file) {
    Serial.println("Failed to open file for writing");
    return;
  }
  if (file.print(message)) {
    Serial.println("File written");
  } else {
    Serial.println("Write failed");
  }
  file.close();
}

void appendFile(fs::FS &fs, const char *path, const char *message) {
  Serial.printf("Appending to file: %s\n", path);

  File file = fs.open(path, FILE_APPEND);
  if (!file) {
    Serial.println("Failed to open file for appending");
    return;
  }
  if (file.print(message)) {
    Serial.println("Message appended");
  } else {
    Serial.println("Append failed");
  }
  file.close();
}

void renameFile(fs::FS &fs, const char *path1, const char *path2) {
  Serial.printf("Renaming file %s to %s\n", path1, path2);
  if (fs.rename(path1, path2)) {
    Serial.println("File renamed");
  } else {
    Serial.println("Rename failed");
  }
}

void deleteFile(fs::FS &fs, const char *path) {
  Serial.printf("Deleting file: %s\n", path);
  if (fs.remove(path)) {
    Serial.println("File deleted");
  } else {
    Serial.println("Delete failed");
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);


  // --- MicroSD Card Reader Setup ---
  #ifdef REASSIGN_PINS
  SPI.begin(sck, miso, mosi, cs);

  if (!SD.begin(cs)) {
#else
  if (!SD.begin()) {
#endif
    Serial.println("Card Mount Failed");
        while (1) delay(10);
  }
  uint8_t cardType = SD.cardType();

  if (cardType == CARD_NONE) {
    Serial.println("No SD card attached");
    while (1) delay(10);
  }
  
  readFile(SD, "/log.csv");

  if (!SD.exists("/log.csv")) { 
  writeFile(SD, "/log.csv", 
    " ,timestamp_ms,accelX,accelY,accelZ,gyroX,gyroY,gyroZ,temp_C,humidity,pressure_hPa,approx_alt_m\n"); 
  }
// --- Run Count File Setup ---

  File countfile = SD.open("/runcount.txt");
  int runNumber = 1;

  // Run 1
  if (!countfile) {
    Serial.println("Failed to open file for reading"); 
    String countLine = String(runNumber);
    writeFile(SD, "/runcount.txt", countLine.c_str());
    countLine = "Run " + String(runNumber) + "\n";
    appendFile(SD, "/log.csv", countLine.c_str());
  }
  // Run 2+
  else {
    runNumber = countfile.parseInt();
    countfile.close();
    runNumber = runNumber + 1;
    String countLine = String(runNumber);
    writeFile(SD, "/runcount.txt", countLine.c_str());
    countLine = "\nRun " + String(runNumber) + "\n";
    appendFile(SD, "/log.csv", countLine.c_str());
  }

  Wire.begin(); // starts I2C on default ESP32 pins (SDA=21, SCL=22)

  // --- MPU6050 setup ---
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) delay(10);
  }
  Serial.println("MPU6050 Found!");
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  // --- BME280 setup ---
  if (!bme.begin(0x76)) {
    Serial.println("Failed to find BME280 chip");
    while (1) delay(10);
  }
  Serial.println("BME280 Found!");

  Serial.println("Setup complete.\n");
  delay(100);
}

void loop() {
  // --- MPU6050 readings ---
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // Fixed heap fragmentation problem
  char buffer [200];
  snprintf (buffer, sizeof(buffer), ",%lu,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f\n", millis(), a.acceleration.x, a.acceleration.y, a.acceleration.z,
    g.gyro.x, g.gyro.y, g.gyro.z, bme.readTemperature(), bme.readHumidity(), bme.readPressure() / 100.0F, readAltitude(SEALEVELPRESSURE_HPA) );

  appendFile(SD, "/log.csv", buffer);
  

  // Print data to serial monitor for debugging/testing
  Serial.println("=== MPU6050 ===");
  Serial.print("Accel X: "); Serial.print(a.acceleration.x);
  Serial.print(", Y: "); Serial.print(a.acceleration.y);
  Serial.print(", Z: "); Serial.print(a.acceleration.z);
  Serial.println(" m/s^2");

  Serial.print("Gyro X: "); Serial.print(g.gyro.x);
  Serial.print(", Y: "); Serial.print(g.gyro.y);
  Serial.print(", Z: "); Serial.print(g.gyro.z);
  Serial.println(" rad/s");

  // --- BME280 readings ---
  Serial.println("=== BME280 ===");
  Serial.print("Temperature: "); Serial.print(bme.readTemperature());
  Serial.println(" *C");
  Serial.print("Humidity: "); Serial.print(bme.readHumidity());
  Serial.println(" %");
  Serial.print("Pressure: "); Serial.print(bme.readPressure() / 100.0F);
  Serial.println(" hPa");
  Serial.print("Approx. Altitude: "); Serial.print(bme.readAltitude(SEALEVELPRESSURE_HPA));
  Serial.println(" m");

  Serial.println();
  delay(1000);
}