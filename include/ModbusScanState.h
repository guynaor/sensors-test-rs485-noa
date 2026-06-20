#pragma once

#include <stdint.h>
#include "ModbusBus.h"

#ifndef APP_MODBUS_SCAN_FIRST_ID
#define APP_MODBUS_SCAN_FIRST_ID 1
#endif
#ifndef APP_MODBUS_SCAN_LAST_ID
#define APP_MODBUS_SCAN_LAST_ID 10
#endif

struct ModbusScanEntry {
  uint8_t id = 0;
  uint16_t value = 0;
  ModbusBus::Result result = ModbusBus::Result::Timeout;
  uint32_t lastScanMs = 0;
};

struct ModbusScanState {
  static constexpr uint8_t kFirstId = APP_MODBUS_SCAN_FIRST_ID;
  static constexpr uint8_t kLastId = APP_MODBUS_SCAN_LAST_ID;
  static constexpr uint8_t kCount = kLastId - kFirstId + 1;

  ModbusScanEntry entries[kCount];
  uint8_t nextIndex = 0;
};
