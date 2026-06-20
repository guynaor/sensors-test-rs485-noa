#include <Arduino.h>
#include <Wire.h>
#include "AppConfig.h"
#include "DisplayManager.h"
#include "ModbusBus.h"
#include "ModbusScanState.h"
#include "RawOledTest.h"
#include "sensors/LuxSensor.h"
#include "sensors/NtuSensor.h"
#include "sensors/ParSensor.h"
#include "sensors/PhSensor.h"

ModbusBus modbus(Serial1, AppConfig::RS485_RX_PIN, AppConfig::RS485_TX_PIN, AppConfig::RS485_DE_RE_PIN);
PhSensor phSensor(modbus);
NtuSensor ntuSensor(modbus);
ParSensor parSensor(modbus);
LuxSensor luxSensor(modbus);
DisplayManager displayManager;
ModbusScanState scanState;

uint32_t lastStatusPrintMs = 0;
uint32_t lastScanPollMs = 0;
uint8_t nextSensorPollIndex = 0;

static void printValueOrNull(const SensorValue& value, uint8_t decimals) {
  if (!value.hasValue) {
    Serial.print("null");
    return;
  }
  Serial.print(value.value, decimals);
}

static const char* compactStatus(uint32_t nowMs, const SensorValue& value) {
  if (!value.hasValue) {
    return "no_data";
  }
  if (value.isStale(nowMs, AppConfig::STALE_AFTER_MS)) {
    return "stale";
  }
  return value.lastReadOk ? "ok" : "error";
}

static void printHumanStatus(uint32_t nowMs) {
  Serial.print("pH=");
  printValueOrNull(phSensor.ph, 2);
  Serial.print(" Tph=");
  printValueOrNull(phSensor.temperatureC, 1);
  Serial.print("C NTU=");
  printValueOrNull(ntuSensor.turbidity, 1);
  Serial.print(" Tntu=");
  printValueOrNull(ntuSensor.temperatureC, 1);
  Serial.print("C PAR=");
  printValueOrNull(parSensor.par, 0);
  Serial.print(" Lux=");
  printValueOrNull(luxSensor.lux, 0);
  Serial.print(" status pH:");
  Serial.print(compactStatus(nowMs, phSensor.ph));
  Serial.print(" NTU:");
  Serial.print(compactStatus(nowMs, ntuSensor.turbidity));
  Serial.print(" PAR:");
  Serial.print(compactStatus(nowMs, parSensor.par));
  Serial.print(" Lux:");
  Serial.println(compactStatus(nowMs, luxSensor.lux));
}

static void printJsonStatus(uint32_t nowMs) {
  Serial.print('{');
  Serial.print("\"ph\":");
  printValueOrNull(phSensor.ph, 2);
  Serial.print(",\"ph_temp_c\":");
  printValueOrNull(phSensor.temperatureC, 1);
  Serial.print(",\"ntu\":");
  printValueOrNull(ntuSensor.turbidity, 1);
  Serial.print(",\"ntu_temp_c\":");
  printValueOrNull(ntuSensor.temperatureC, 1);
  Serial.print(",\"par\":");
  printValueOrNull(parSensor.par, 0);
  Serial.print(",\"lux\":");
  printValueOrNull(luxSensor.lux, 0);
  Serial.print(",\"errors\":{");
  Serial.print("\"ph\":");
  Serial.print(phSensor.ph.failureCount);
  Serial.print(",\"ph_temp_c\":");
  Serial.print(phSensor.temperatureC.failureCount);
  Serial.print(",\"ntu\":");
  Serial.print(ntuSensor.turbidity.failureCount);
  Serial.print(",\"ntu_temp_c\":");
  Serial.print(ntuSensor.temperatureC.failureCount);
  Serial.print(",\"par\":");
  Serial.print(parSensor.par.failureCount);
  Serial.print(",\"lux\":");
  Serial.print(luxSensor.lux.failureCount);
  Serial.print("},\"status\":{");
  Serial.print("\"ph\":\"");
  Serial.print(compactStatus(nowMs, phSensor.ph));
  Serial.print("\",\"ntu\":\"");
  Serial.print(compactStatus(nowMs, ntuSensor.turbidity));
  Serial.print("\",\"par\":\"");
  Serial.print(compactStatus(nowMs, parSensor.par));
  Serial.print("\",\"lux\":\"");
  Serial.print(compactStatus(nowMs, luxSensor.lux));
  Serial.println("\"}}");
}

static void pollNextDueSensor(uint32_t nowMs) {
  for (uint8_t checked = 0; checked < 4; ++checked) {
    const uint8_t sensorIndex = nextSensorPollIndex;
    nextSensorPollIndex = (nextSensorPollIndex + 1) % 4;

    switch (sensorIndex) {
      case 0:
        if (phSensor.isDue(nowMs)) {
          phSensor.poll(nowMs);
          return;
        }
        break;
      case 1:
        if (ntuSensor.isDue(nowMs)) {
          ntuSensor.poll(nowMs);
          return;
        }
        break;
      case 2:
        if (parSensor.isDue(nowMs)) {
          parSensor.poll(nowMs);
          return;
        }
        break;
      case 3:
        if (luxSensor.isDue(nowMs)) {
          luxSensor.poll(nowMs);
          return;
        }
        break;
    }
  }
}

static void initScanState() {
  for (uint8_t i = 0; i < ModbusScanState::kCount; ++i) {
    scanState.entries[i].id = ModbusScanState::kFirstId + i;
  }
}

static void pollNextScanId(uint32_t nowMs) {
  if (lastScanPollMs != 0 && static_cast<uint32_t>(nowMs - lastScanPollMs) < 250) {
    return;
  }
  lastScanPollMs = nowMs;

  auto& entry = scanState.entries[scanState.nextIndex];
  uint16_t value = 0;
  entry.result = modbus.readHoldingRegisters(entry.id,
                                             0x0000,
                                             1,
                                             &value,
                                             AppConfig::MODBUS_TIMEOUT_MS,
                                             0);
  if (entry.result == ModbusBus::Result::Ok) {
    entry.value = value;
  }
  entry.lastScanMs = nowMs;
  scanState.nextIndex = (scanState.nextIndex + 1) % ModbusScanState::kCount;
}

static void scanI2cBus() {
  if (AppConfig::OLED_RESET_PIN >= 0) {
    pinMode(AppConfig::OLED_RESET_PIN, OUTPUT);
    digitalWrite(AppConfig::OLED_RESET_PIN, LOW);
    delay(20);
    digitalWrite(AppConfig::OLED_RESET_PIN, HIGH);
    delay(100);
    Serial.printf("OLED reset pulse on GPIO%d\n", AppConfig::OLED_RESET_PIN);
  }

  Wire.begin(AppConfig::I2C_SDA_PIN, AppConfig::I2C_SCL_PIN);
  Serial.print("I2C scan:");
  uint8_t foundCount = 0;

  for (uint8_t address = 1; address < 127; ++address) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.printf(" 0x%02X", address);
      ++foundCount;
    }
  }

  if (foundCount == 0) {
    Serial.print(" no devices found");
  }
  Serial.println();
}

void setup() {
  Serial.begin(AppConfig::SERIAL_BAUD);
  delay(300);

  Serial.println();
  Serial.println("Aqua Sensors ESP32 Modbus monitor");
  Serial.printf("RS485 UART1: RX=%d TX=%d DE=%d RE=%d(%s) SHDN=%d(%s) BOOST=%d(%s) baud=%lu 8N1\n",
                AppConfig::RS485_RX_PIN,
                AppConfig::RS485_TX_PIN,
                AppConfig::RS485_DE_RE_PIN,
                AppConfig::RS485_ENABLE_PIN,
                AppConfig::RS485_ENABLE_ACTIVE_HIGH ? "high" : "low",
                AppConfig::RS485_SHUTDOWN_PIN,
                AppConfig::RS485_SHUTDOWN_ACTIVE_HIGH ? "high" : "low",
                AppConfig::RS485_BOOST_ENABLE_PIN,
                AppConfig::RS485_BOOST_ACTIVE_HIGH ? "high" : "low",
                static_cast<unsigned long>(AppConfig::MODBUS_BAUD));
  Serial.printf("OLED I2C: SDA=%d SCL=%d address=0x%02X\n",
                AppConfig::I2C_SDA_PIN,
                AppConfig::I2C_SCL_PIN,
                AppConfig::OLED_I2C_ADDRESS);
  scanI2cBus();

#if APP_RAW_OLED_TEST
  RawOledTest::begin();
  Serial.println("Raw OLED test mode: U8g2 and sensor polling disabled");
  while (true) {
    RawOledTest::render(millis());
    delay(10);
  }
#endif

  displayManager.begin();
  displayManager.renderBoot("OLED OK", "Starting RS485...");
  delay(AppConfig::OLED_BOOT_HOLD_MS);

  modbus.begin(AppConfig::MODBUS_BAUD, AppConfig::MODBUS_SERIAL_CONFIG);
  initScanState();

#if APP_DISPLAY_STATIC_TEST
  Serial.println("OLED static test mode: sensor polling disabled");
  while (true) {
    delay(1000);
  }
#endif
}

void loop() {
  const uint32_t nowMs = millis();

  if (AppConfig::MODBUS_ID_SCAN) {
    pollNextScanId(nowMs);
    displayManager.renderScan(nowMs, scanState);
    delay(5);
    return;
  }

  displayManager.render(nowMs, phSensor, ntuSensor, parSensor, luxSensor);
  pollNextDueSensor(nowMs);

  if (lastStatusPrintMs == 0 ||
      static_cast<uint32_t>(nowMs - lastStatusPrintMs) >= AppConfig::STATUS_PRINT_MS) {
    lastStatusPrintMs = nowMs;
    printHumanStatus(nowMs);
    if (AppConfig::SERIAL_JSON_ENABLED) {
      printJsonStatus(nowMs);
    }
  }

  delay(5);
}
