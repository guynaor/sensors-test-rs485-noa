#include "DisplayManager.h"
#include "DashboardStatus.h"

DisplayManager::DisplayManager()
    : display_(U8G2_R0,
               AppConfig::I2C_SCL_PIN,
               AppConfig::I2C_SDA_PIN,
               AppConfig::OLED_RESET_PIN >= 0 ? AppConfig::OLED_RESET_PIN : U8X8_PIN_NONE) {}

void DisplayManager::begin() {
  display_.setI2CAddress(AppConfig::OLED_I2C_ADDRESS << 1);
  display_.begin();
  display_.sendF("ca", 0xAD, 0x8B);
  display_.setPowerSave(0);
  display_.setContrast(180);
  display_.clearBuffer();
  display_.sendBuffer();
}

void DisplayManager::renderBoot(const char* line1, const char* line2) {
  display_.clearBuffer();
  display_.setFont(u8g2_font_7x13B_tf);
  display_.drawStr(0, 13, "Aqua Sensors");
  display_.drawHLine(0, 17, 128);
  display_.setFont(u8g2_font_6x10_tf);
  display_.drawStr(0, 33, line1);
  display_.drawStr(0, 46, line2);
  display_.drawFrame(0, 54, 128, 8);
  display_.drawBox(2, 56, 42, 4);
  display_.sendBuffer();
}

void DisplayManager::render(uint32_t nowMs,
                            const PhSensor& phSensor,
                            const NtuSensor& ntuSensor,
                            const ParSensor& parSensor,
                            const LuxSensor& luxSensor) {
  if (lastRefreshMs_ != 0 &&
      static_cast<uint32_t>(nowMs - lastRefreshMs_) < AppConfig::DISPLAY_REFRESH_MS) {
    return;
  }
  lastRefreshMs_ = nowMs;

  display_.clearBuffer();
  display_.setFont(u8g2_font_6x10_tf);
  if (AppConfig::PH_RAW_DIAGNOSTIC) {
    drawPhDiagnosticPage(nowMs, phSensor);
  } else {
    drawMainPage(nowMs, phSensor, ntuSensor, parSensor, luxSensor);
  }
  display_.sendBuffer();
}

void DisplayManager::renderScan(uint32_t nowMs, const ModbusScanState& scanState) {
  if (lastRefreshMs_ != 0 &&
      static_cast<uint32_t>(nowMs - lastRefreshMs_) < AppConfig::DISPLAY_REFRESH_MS) {
    return;
  }
  lastRefreshMs_ = nowMs;

  display_.clearBuffer();
  display_.setFont(u8g2_font_6x10_tf);
  display_.drawStr(0, 9, "Modbus ID scan R0");
  if (((nowMs / 500) % 2) == 0) {
    display_.drawBox(121, 2, 5, 5);
  } else {
    display_.drawFrame(121, 2, 5, 5);
  }
  display_.drawHLine(0, 11, 128);

  const uint8_t pageCount = (ModbusScanState::kCount + 9) / 10;
  const uint8_t page = pageCount == 0 ? 0 : (nowMs / 5000) % pageCount;
  const uint8_t firstIndex = page * 10;
  for (uint8_t row = 0; row < 5; ++row) {
    const uint8_t leftIndex = firstIndex + row * 2;
    const uint8_t rightIndex = leftIndex + 1;
    const uint8_t y = 23 + row * 10;

    if (leftIndex >= ModbusScanState::kCount) {
      break;
    }
    const auto& left = scanState.entries[leftIndex];
    display_.setCursor(0, y);
    if (left.result == ModbusBus::Result::Ok) {
      display_.printf("%02u:%04X", left.id, left.value);
    } else {
      display_.printf("%02u:%s", left.id, resultCode(left.result));
    }

    if (rightIndex >= ModbusScanState::kCount) {
      continue;
    }
    const auto& right = scanState.entries[rightIndex];
    display_.setCursor(64, y);
    if (right.result == ModbusBus::Result::Ok) {
      display_.printf("%02u:%04X", right.id, right.value);
    } else {
      display_.printf("%02u:%s", right.id, resultCode(right.result));
    }
  }

  display_.sendBuffer();
}

void DisplayManager::drawPhDiagnosticPage(uint32_t nowMs, const PhSensor& phSensor) {
  char ph[16];
  char phTemp[16];
  formatReading(phSensor.ph, ph, sizeof(ph), 3);
  formatReading(phSensor.temperatureC, phTemp, sizeof(phTemp), 2);

  display_.drawStr(0, 9, "pH Raw ID1");
  if (((nowMs / 500) % 2) == 0) {
    display_.drawBox(121, 2, 5, 5);
  } else {
    display_.drawFrame(121, 2, 5, 5);
  }
  display_.drawHLine(0, 11, 128);

  display_.setCursor(0, 23);
  display_.printf("R0 %04X R1 %04X", phSensor.rawPh[0], phSensor.rawPh[1]);
  display_.setCursor(0, 35);
  display_.printf("R2 %04X R3 %04X", phSensor.rawTemperature[0], phSensor.rawTemperature[1]);
  display_.setCursor(0, 47);
  display_.print("pH ");
  display_.print(ph);
  display_.print(" T ");
  display_.print(phTemp);
  display_.setCursor(0, 59);
  display_.print("Result ");
  display_.print(resultCode(phSensor.lastResult()));
  display_.print(" ws ");
  display_.print(AppConfig::PH_FLOAT_WORD_SWAP ? "Y" : "N");
}

void DisplayManager::drawMainPage(uint32_t nowMs,
                                  const PhSensor& phSensor,
                                  const NtuSensor& ntuSensor,
                                  const ParSensor& parSensor,
                                  const LuxSensor& luxSensor) {
  char ph[16];
  char phTemp[16];
  char ntu[16];
  char ntuTemp[16];
  char par[16];
  char lux[16];
  formatReading(phSensor.ph, ph, sizeof(ph), 2);
  formatReading(phSensor.temperatureC, phTemp, sizeof(phTemp), 1);
  formatReading(ntuSensor.turbidity, ntu, sizeof(ntu), 1);
  formatReading(ntuSensor.temperatureC, ntuTemp, sizeof(ntuTemp), 1);
  formatReading(parSensor.par, par, sizeof(par), 0);
  formatReading(luxSensor.lux, lux, sizeof(lux), 0);

  display_.drawStr(0, 9, "Aqua Sensors");
  if (((nowMs / 500) % 2) == 0) {
    display_.drawBox(121, 2, 5, 5);
  } else {
    display_.drawFrame(121, 2, 5, 5);
  }
  display_.drawHLine(0, 11, 128);

  display_.setCursor(0, 22);
  display_.print("pH ");
  display_.print(ph);
  display_.print(" T ");
  display_.print(phTemp);
  display_.print("C");
  if (DashboardStatus::isBad(nowMs, phSensor.ph, AppConfig::STALE_AFTER_MS) ||
      DashboardStatus::isBad(nowMs, phSensor.temperatureC, AppConfig::STALE_AFTER_MS)) {
    display_.drawStr(113, 22, resultCode(phSensor.lastResult()));
  }

  display_.setCursor(0, 34);
  display_.print("NTU ");
  display_.print(ntu);
  display_.print(" T ");
  display_.print(ntuTemp);
  display_.print("C");
  if (DashboardStatus::isBad(nowMs, ntuSensor.turbidity, AppConfig::STALE_AFTER_MS) ||
      DashboardStatus::isBad(nowMs, ntuSensor.temperatureC, AppConfig::STALE_AFTER_MS)) {
    display_.drawStr(113, 34, resultCode(ntuSensor.lastResult()));
  }

  display_.setCursor(0, 46);
  display_.print("PAR ");
  display_.print(par);
  display_.print(" umol");
  if (DashboardStatus::isBad(nowMs, parSensor.par, AppConfig::STALE_AFTER_MS)) {
    display_.drawStr(113, 46, resultCode(parSensor.lastResult()));
  }

  display_.setCursor(0, 58);
  display_.print("Light ");
  display_.print(lux);
  display_.print(" lx");
  if (DashboardStatus::isBad(nowMs, luxSensor.lux, AppConfig::STALE_AFTER_MS)) {
    display_.drawStr(113, 58, resultCode(luxSensor.lastResult()));
  }
}

void DisplayManager::formatReading(const SensorValue& value,
                                   char* buffer,
                                   size_t bufferSize,
                                   uint8_t decimals) {
  if (!value.hasValue) {
    snprintf(buffer, bufferSize, "--");
    return;
  }
  snprintf(buffer, bufferSize, "%.*f", decimals, value.value);
}

const char* DisplayManager::resultCode(ModbusBus::Result result) {
  switch (result) {
    case ModbusBus::Result::Ok:
      return "OK";
    case ModbusBus::Result::Timeout:
      return "TO";
    case ModbusBus::Result::CrcError:
      return "CR";
    case ModbusBus::Result::InvalidResponse:
      return "IN";
    case ModbusBus::Result::ExceptionResponse:
      return "EX";
    default:
      return "??";
  }
}
