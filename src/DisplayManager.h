#pragma once

#include <U8g2lib.h>
#include <Wire.h>
#include "AppConfig.h"
#include "ModbusScanState.h"
#include "sensors/LuxSensor.h"
#include "sensors/NtuSensor.h"
#include "sensors/ParSensor.h"
#include "sensors/PhSensor.h"

#if APP_OLED_DRIVER == APP_OLED_DRIVER_SH1106
using OledDriver = U8G2_SH1106_128X64_NONAME_F_SW_I2C;
#elif APP_OLED_DRIVER == APP_OLED_DRIVER_SSD1306
using OledDriver = U8G2_SSD1306_128X64_NONAME_F_SW_I2C;
#elif APP_OLED_DRIVER == APP_OLED_DRIVER_SSD1305_ADAFRUIT
using OledDriver = U8G2_SSD1305_128X64_ADAFRUIT_F_SW_I2C;
#elif APP_OLED_DRIVER == APP_OLED_DRIVER_SSD1305_RAYSTAR
using OledDriver = U8G2_SSD1305_128X64_RAYSTAR_F_SW_I2C;
#elif APP_OLED_DRIVER == APP_OLED_DRIVER_SSD1312
using OledDriver = U8G2_SSD1312_128X64_NONAME_F_SW_I2C;
#elif APP_OLED_DRIVER == APP_OLED_DRIVER_SSD1315
using OledDriver = U8G2_SSD1315_128X64_NONAME_F_SW_I2C;
#elif APP_OLED_DRIVER == APP_OLED_DRIVER_SSD1325_NHD
using OledDriver = U8G2_SSD1325_NHD_128X64_F_SW_I2C;
#elif APP_OLED_DRIVER == APP_OLED_DRIVER_SSD1309_NONAME2
using OledDriver = U8G2_SSD1309_128X64_NONAME2_F_SW_I2C;
#else
using OledDriver = U8G2_SSD1309_128X64_NONAME0_F_SW_I2C;
#endif

class DisplayManager {
 public:
  DisplayManager();

  void begin();
  void renderBoot(const char* line1, const char* line2);
  void render(uint32_t nowMs,
              const PhSensor& phSensor,
              const NtuSensor& ntuSensor,
              const ParSensor& parSensor,
              const LuxSensor& luxSensor);
  void renderScan(uint32_t nowMs, const ModbusScanState& scanState);

 private:
  void drawMainPage(uint32_t nowMs,
                    const PhSensor& phSensor,
                    const NtuSensor& ntuSensor,
                    const ParSensor& parSensor,
                    const LuxSensor& luxSensor);
  void drawPhDiagnosticPage(uint32_t nowMs, const PhSensor& phSensor);
  static void formatReading(const SensorValue& value, char* buffer, size_t bufferSize, uint8_t decimals);
  static const char* resultCode(ModbusBus::Result result);

  OledDriver display_;
  uint32_t lastRefreshMs_ = 0;
};
