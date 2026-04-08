#include <Arduino.h>
#include <Wire.h>
#include "hscdtd008a.h" 

#define ADDR_QMC     0x0D
#define ADDR_MINIMU  0x1C
#define ADDR_CJMCU   0x0C

HSCDTD008A geomag;

void writeReg(uint8_t addr, uint8_t reg, uint8_t val) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

void setup() {
  Serial.begin(500000);
  Wire.begin(8, 9);
  delay(2000);

  // init QMC5883L
  writeReg(ADDR_QMC, 0x09, 0x1D);
  
  // init MinIMU-9 (LIS3MDL)
  writeReg(ADDR_MINIMU, 0x20, 0x70);
  writeReg(ADDR_MINIMU, 0x22, 0x00);

  hscdtd_status_t status;

  // init CJMCU-008
  // writeReg(ADDR_CJMCU, 0x08, 0x08);
  // delay(10);
  // writeReg(ADDR_CJMCU, 0x08, 0x01);

  geomag.begin();
  // If you know the I2C address is different than in the provided
  // data sheet. Uncomment the line below, and configure the address.
  // geomag.begin(0x0F);

  // Initialize the hardware.
  status = geomag.initialize();
  if (status != HSCDTD_STAT_OK) {
    Serial.println("Failed to initialize sensor. Check wiring.");
    // Halt program here.
    while (true) { delay(1); }
  }
  // Compensate for temperature.
  geomag.temperatureCompensation();
} 

void loop() {
  int16_t qx, qy, qz;
  int16_t mx, my, mz;
  int16_t cx, cy, cz;

  // read QMC
  Wire.beginTransmission(ADDR_QMC);
  Wire.write(0x00);
  Wire.endTransmission();
  Wire.requestFrom(ADDR_QMC, 6);
  if(Wire.available() == 6) {
    qx = Wire.read() | (Wire.read() << 8);
    qy = Wire.read() | (Wire.read() << 8);
    qz = Wire.read() | (Wire.read() << 8);
  }

  // read miniMU
  Wire.beginTransmission(ADDR_MINIMU);
  Wire.write(0x28 | 0x80);
  Wire.endTransmission();
  Wire.requestFrom(ADDR_MINIMU, 6);
  if(Wire.available() == 6) {
    mx = Wire.read() | (Wire.read() << 8);
    my = Wire.read() | (Wire.read() << 8);
    mz = Wire.read() | (Wire.read() << 8);
  }

  // // read CJMCU
  // writeReg(ADDR_CJMCU, 0x08, 0x01); 
  // Wire.beginTransmission(ADDR_CJMCU);
  // Wire.write(0x00);
  // Wire.endTransmission();
  // Wire.requestFrom(ADDR_CJMCU, 6);
  // if(Wire.available() == 6) {
  //   cx = Wire.read() | (Wire.read() << 8);
  //   cy = Wire.read() | (Wire.read() << 8);
  //   cz = Wire.read() | (Wire.read() << 8);
  // } else {
  //   cx = cy = cz = 0;
  // }

  hscdtd_status_t status;

  // Explicitly start a reading.
  status = geomag.startMeasurement();

   if (status == HSCDTD_STAT_OK) {
    cx = geomag.mag.mag_x;
    cy = geomag.mag.mag_y;
    cz = geomag.mag.mag_z;
   }

  // output
  //Serial.println("\n----------------------------------------");
  //Serial.print("TIMESTAMP: "); Serial.print(millis()); Serial.println(" ms");

  Serial.print("QMC5883L");
  Serial.print(","); 
  Serial.print(qx);
  Serial.print(","); 
  Serial.print(qy);
  Serial.print(","); 
  Serial.println(qz);
  // Serial.println("---------");

  Serial.print("MinIMU");
  Serial.print(","); 
  Serial.print(mx);
  Serial.print(","); 
  Serial.print(my);
  Serial.print(","); 
  Serial.println(mz);
  // Serial.println("---------");

  Serial.print("CJMCU-008");
  Serial.print(","); 
  Serial.print(cx);
  Serial.print(","); 
  Serial.print(cy);
  Serial.print(","); 
  Serial.println(cz);
  //if (cx == 0 && cy == 0 && cz == 0) Serial.println("(No data from CJMCU)");
  // Serial.println("----------------------------------------");

  delay(2);
}