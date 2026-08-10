/*
  I2C Scanner for Arduino Uno & PCA9685 Verification
  --------------------------------------------------
  Scans all I2C addresses (1 to 127) and prints active devices
  to the Serial Monitor at 9600 baud.

  Expected output for PCA9685:
  - Device found at address 0x40 (PCA9685 Default Address)
  - Device found at address 0x70 (PCA9685 All-Call Address)
*/

#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(9600);
  while (!Serial); // Wait for serial port connection
  Serial.println("\nI2C Scanner Initializing...");
}

void loop() {
  byte error, address;
  int nDevices = 0;

  Serial.println("Scanning I2C bus...");

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("I2C device found at address 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);
      Serial.println(" !");
      nDevices++;
    } else if (error == 4) {
      Serial.print("Unknown error at address 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
    }
  }

  if (nDevices == 0) {
    Serial.println("No I2C devices found. Check SDA/SCL wiring and VCC/GND connections.");
  } else {
    Serial.println("I2C Scan Complete.\n");
  }

  delay(5000); // Rescan every 5 seconds
}
