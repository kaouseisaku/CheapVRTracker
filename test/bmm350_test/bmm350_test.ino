#include <Wire.h>

#include "bmm350.h"

struct bmm350_dev gBMM350_dev;

BMM350_INTF_RET_TYPE readBMM350(uint8_t reg_addr, uint8_t *reg_data, uint32_t len, void *intf_ptr)
{
  int8_t ret;

  Wire.beginTransmission(BMM350_I2C_ADSEL_SET_LOW);
  Wire.write(reg_addr);
  ret = Wire.endTransmission(false);

  if (ret == 0) {
    uint32_t i = 0;

    Wire.requestFrom(BMM350_I2C_ADSEL_SET_LOW, (int)len);
    while (Wire.available()) {
      reg_data[i++] = Wire.read();  // Receive a byte as character
    }
  }

  return ret;
}

BMM350_INTF_RET_TYPE writeBMM350(uint8_t reg_addr, const uint8_t *reg_data, uint32_t len, void *intf_ptr)
{
  int8_t ret;

  Wire.beginTransmission(BMM350_I2C_ADSEL_SET_LOW);
  Wire.write(reg_addr);
  Wire.write(reg_data, (int)len);
  ret = Wire.endTransmission();
  return ret;
}

void delay_usBMM350(uint32_t period, void *intf_ptr)
{
  delayMicroseconds(period);
}

void setup() {
  int8_t ret;
	
  Serial.begin(115200);

  gBMM350_dev.read = *readBMM350;
  gBMM350_dev.write = *writeBMM350;
  gBMM350_dev.delay_us = *delay_usBMM350;

  Wire.begin();

  ret = bmm350_init(&gBMM350_dev);
  if (ret < 0) {
    Serial.print("ERROR:bmm350_init\n");
  }
}

void loop() {

    struct bmm350_mag_temp_data mag_temp_data;

    int ret = bmm350_get_compensated_mag_xyz_temp_data(&mag_temp_data, &gBMM350_dev);

    if (ret == 0) {
      Serial.print(mag_temp_data.x);
      Serial.print(",");
      Serial.print(mag_temp_data.y);
      Serial.print(",");
      Serial.print(mag_temp_data.z);
      Serial.print(",");
      Serial.print(mag_temp_data.temperature);
      Serial.print("\n");
    }
}
