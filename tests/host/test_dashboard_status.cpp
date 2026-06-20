#include <cassert>
#include "DashboardStatus.h"

int main() {
  SensorValue missing;
  assert(DashboardStatus::isBad(1000, missing, 10000));

  SensorValue ok;
  ok.hasValue = true;
  ok.lastReadOk = true;
  ok.lastUpdateMs = 1000;
  assert(!DashboardStatus::isBad(5000, ok, 10000));

  SensorValue failed = ok;
  failed.lastReadOk = false;
  assert(DashboardStatus::isBad(5000, failed, 10000));

  SensorValue stale = ok;
  stale.lastUpdateMs = 1000;
  assert(DashboardStatus::isBad(12001, stale, 10000));

  return 0;
}
