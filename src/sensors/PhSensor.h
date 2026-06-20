#pragma once

#include "AppConfig.h"
#include "ModbusSensor.h"

class PhSensor : public ModbusSensor {
 public:
  explicit PhSensor(ModbusBus& bus) : ModbusSensor(bus) {
    ph.unit = "pH";
    temperatureC.unit = "C";
  }

  const char* name() const override { return "pH"; }
  bool isDue(uint32_t nowMs) const { return due(nowMs, lastPollMs_, AppConfig::PH_POLL_MS); }
  bool poll(uint32_t nowMs) override;
  bool hasError() const override { return !ph.lastReadOk || !temperatureC.lastReadOk; }

  SensorValue ph;
  SensorValue temperatureC;
  uint16_t rawPh[2] = {0, 0};
  uint16_t rawTemperature[2] = {0, 0};

 private:
  uint32_t lastPollMs_ = 0;
};
