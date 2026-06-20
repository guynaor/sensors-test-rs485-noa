#include "RawOledTest.h"
#include <Wire.h>
#include "AppConfig.h"

namespace {

constexpr uint8_t kWidth = 128;
constexpr uint8_t kPages = 8;

void writeCommand(uint8_t command) {
  Wire.beginTransmission(AppConfig::OLED_I2C_ADDRESS);
  Wire.write(0x00);
  Wire.write(command);
  Wire.endTransmission();
}

void writeCommand(uint8_t command, uint8_t value) {
  Wire.beginTransmission(AppConfig::OLED_I2C_ADDRESS);
  Wire.write(0x00);
  Wire.write(command);
  Wire.write(value);
  Wire.endTransmission();
}

void setPage(uint8_t page) {
  writeCommand(static_cast<uint8_t>(0xB0 | page));
  writeCommand(0x00);
  writeCommand(0x10);
}

void fillPattern(uint8_t mode) {
  for (uint8_t page = 0; page < kPages; ++page) {
    setPage(page);

    for (uint8_t chunk = 0; chunk < 8; ++chunk) {
      Wire.beginTransmission(AppConfig::OLED_I2C_ADDRESS);
      Wire.write(0x40);
      for (uint8_t i = 0; i < 16; ++i) {
        const uint8_t x = static_cast<uint8_t>(chunk * 16 + i);
        uint8_t value = 0x00;
        if (mode == 0) {
          value = 0xFF;
        } else if (mode == 1) {
          value = ((x / 8 + page) % 2 == 0) ? 0xFF : 0x00;
        } else {
          value = (x % 16 < 8) ? 0xAA : 0x55;
        }
        Wire.write(value);
      }
      Wire.endTransmission();
      delayMicroseconds(300);
    }
  }
}

}  // namespace

namespace RawOledTest {

void begin() {
  Wire.begin(AppConfig::I2C_SDA_PIN, AppConfig::I2C_SCL_PIN);
  Wire.setClock(100000);
  delay(100);

  // SSD1309-style init with explicit DC-DC enable. Many 2.42" SSD1309 I2C
  // boards use this command instead of the SSD1306 charge-pump command.
  writeCommand(0xAE);        // display off
  writeCommand(0xD5, 0xA0);  // clock divide / oscillator
  writeCommand(0x40);        // start line 0
  writeCommand(0x20, 0x02);  // page addressing mode
  writeCommand(0xA1);        // segment remap
  writeCommand(0xC8);        // COM scan direction
  writeCommand(0xDA, 0x12);  // COM pins
  writeCommand(0xAD, 0x8B);  // SSD1309 DC-DC enable
  writeCommand(0x81, 0xFF);  // max contrast for visibility test
  writeCommand(0xD9, 0xD3);  // precharge
  writeCommand(0xDB, 0x20);  // VCOMH
  writeCommand(0xA4);        // resume RAM display
  writeCommand(0xA6);        // normal display
  writeCommand(0x2E);        // deactivate scroll
  writeCommand(0xAF);        // display on

  fillPattern(0);
  writeCommand(0xA5);  // force all pixels on, independent of display RAM
}

void render(uint32_t nowMs) {
  static uint32_t lastMs = 0;
  if (lastMs == 0 || static_cast<uint32_t>(nowMs - lastMs) >= 250) {
    lastMs = nowMs;
    writeCommand(0xAD, 0x8B);
    writeCommand(0xA5);
    writeCommand(0xAF);
  }
}

}  // namespace RawOledTest
