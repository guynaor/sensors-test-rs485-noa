#include "sensors/ParSensor.h"
#include "AppConfig.h"
#include "ModbusBus.h"

bool ParSensor::poll(uint32_t nowMs) {
  if (!due(nowMs, lastPollMs_, AppConfig::PAR_POLL_MS)) {
    return false;
  }
  lastPollMs_ = nowMs;

  uint16_t raw = 0;
  const auto result = bus_.readHoldingRegisters(AppConfig::PAR_SENSOR_ID,
                                               AppConfig::PAR_REGISTER_VALUE,
                                               1,
                                               &raw,
                                               AppConfig::MODBUS_TIMEOUT_MS,
                                               AppConfig::MODBUS_RETRIES);
  lastResult_ = result;
  if (result != ModbusBus::Result::Ok) {
    markFailure(par);
    return false;
  }

  markSuccess(par, static_cast<float>(raw), nowMs);
  return true;
}
