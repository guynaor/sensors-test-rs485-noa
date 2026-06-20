#pragma once

#include "AppConfig.h"
#include "ModbusSensor.h"

class ParSensor : public ModbusSensor {
 public:
  explicit ParSensor(ModbusBus& bus) : ModbusSensor(bus) {
    par.unit = "umol/m2/s";
  }

  const char* name() const override { return "PAR"; }
  bool isDue(uint32_t nowMs) const { return due(nowMs, lastPollMs_, AppConfig::PAR_POLL_MS); }
  bool poll(uint32_t nowMs) override;
  bool hasError() const override { return !par.lastReadOk; }

  SensorValue par;

 private:
  uint32_t lastPollMs_ = 0;
};
