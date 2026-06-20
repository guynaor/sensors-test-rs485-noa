#include "sensors/PhSensor.h"
#include "AppConfig.h"
#include "ModbusBus.h"
#include "RegisterDecode.h"

bool PhSensor::poll(uint32_t nowMs) {
  if (!due(nowMs, lastPollMs_, AppConfig::PH_POLL_MS)) {
    return false;
  }
  lastPollMs_ = nowMs;

  uint16_t registers[2] = {0, 0};
  bool ok = true;

  auto result = bus_.readHoldingRegisters(AppConfig::PH_SENSOR_ID,
                                          AppConfig::PH_REGISTER_PH,
                                          2,
                                          registers,
                                          AppConfig::MODBUS_TIMEOUT_MS,
                                          AppConfig::MODBUS_RETRIES);
  lastResult_ = result;
  if (result == ModbusBus::Result::Ok) {
    rawPh[0] = registers[0];
    rawPh[1] = registers[1];
    markSuccess(ph,
                RegisterDecode::decodeFloat32(registers[0], registers[1], AppConfig::PH_FLOAT_WORD_SWAP),
                nowMs);
  } else {
    markFailure(ph);
    ok = false;
  }

  result = bus_.readHoldingRegisters(AppConfig::PH_SENSOR_ID,
                                     AppConfig::PH_REGISTER_TEMP_C,
                                     2,
                                     registers,
                                     AppConfig::MODBUS_TIMEOUT_MS,
                                     AppConfig::MODBUS_RETRIES);
  lastResult_ = result;
  if (result == ModbusBus::Result::Ok) {
    rawTemperature[0] = registers[0];
    rawTemperature[1] = registers[1];
    markSuccess(temperatureC,
                RegisterDecode::decodeFloat32(registers[0], registers[1], AppConfig::PH_FLOAT_WORD_SWAP),
                nowMs);
  } else {
    markFailure(temperatureC);
    ok = false;
  }

  return ok;
}
