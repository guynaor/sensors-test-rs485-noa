#include "sensors/NtuSensor.h"
#include "AppConfig.h"
#include "ModbusBus.h"
#include "RegisterDecode.h"

bool NtuSensor::poll(uint32_t nowMs) {
  if (!due(nowMs, lastPollMs_, AppConfig::NTU_POLL_MS)) {
    return false;
  }
  lastPollMs_ = nowMs;

  uint16_t registers[2] = {0, 0};
  const auto result = bus_.readHoldingRegisters(AppConfig::NTU_SENSOR_ID,
                                               AppConfig::NTU_REGISTER_TURBIDITY,
                                               2,
                                               registers,
                                               AppConfig::MODBUS_TIMEOUT_MS,
                                               AppConfig::MODBUS_RETRIES);
  lastResult_ = result;
  if (result != ModbusBus::Result::Ok) {
    markFailure(turbidity);
    markFailure(temperatureC);
    return false;
  }

  markSuccess(turbidity,
              RegisterDecode::scaleUnsigned(registers[0], AppConfig::NTU_TURBIDITY_DIVISOR),
              nowMs);
  markSuccess(temperatureC,
              RegisterDecode::scaleSigned(registers[1], AppConfig::NTU_TEMPERATURE_DIVISOR),
              nowMs);
  return true;
}
