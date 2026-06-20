#pragma once

#include <stdint.h>
#include "SensorValue.h"

namespace DashboardStatus {

inline bool isBad(uint32_t nowMs, const SensorValue& value, uint32_t staleAfterMs) {
  return !value.hasValue || !value.lastReadOk || value.isStale(nowMs, staleAfterMs);
}

}  // namespace DashboardStatus
