#include "sensors/LuxSensor.h"
#include "AppConfig.h"
#include "ModbusBus.h"

bool LuxSensor::poll(uint32_t nowMs) {
  if (!due(nowMs, lastPollMs_, AppConfig::LUX_POLL_MS)) {
    return false;
  }
  lastPollMs_ = nowMs;

  uint16_t raw = 0;
  const auto result = bus_.readHoldingRegisters(AppConfig::LUX_SENSOR_ID,
                                               AppConfig::LUX_REGISTER_VALUE,
                                               1,
                                               &raw,
                                               AppConfig::MODBUS_TIMEOUT_MS,
                                               AppConfig::MODBUS_RETRIES);
  lastResult_ = result;
  if (result != ModbusBus::Result::Ok) {
    markFailure(lux);
    return false;
  }

  markSuccess(lux, static_cast<float>(raw), nowMs);
  return true;
}
