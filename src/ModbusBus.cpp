#include "ModbusBus.h"
#include "AppConfig.h"

ModbusBus::ModbusBus(HardwareSerial& serial, int rxPin, int txPin, int directionPin)
    : serial_(serial), rxPin_(rxPin), txPin_(txPin), directionPin_(directionPin) {}

void ModbusBus::begin(uint32_t baud, uint32_t serialConfig) {
  if (AppConfig::RS485_BOOST_ENABLE_PIN >= 0) {
    pinMode(AppConfig::RS485_BOOST_ENABLE_PIN, OUTPUT);
    digitalWrite(AppConfig::RS485_BOOST_ENABLE_PIN,
                 AppConfig::RS485_BOOST_ACTIVE_HIGH ? HIGH : LOW);
  }
  if (AppConfig::RS485_SHUTDOWN_PIN >= 0) {
    pinMode(AppConfig::RS485_SHUTDOWN_PIN, OUTPUT);
    digitalWrite(AppConfig::RS485_SHUTDOWN_PIN,
                 AppConfig::RS485_SHUTDOWN_ACTIVE_HIGH ? HIGH : LOW);
  }
  if (AppConfig::RS485_ENABLE_PIN >= 0) {
    pinMode(AppConfig::RS485_ENABLE_PIN, OUTPUT);
    digitalWrite(AppConfig::RS485_ENABLE_PIN, AppConfig::RS485_ENABLE_ACTIVE_HIGH ? HIGH : LOW);
  }
  if (directionPin_ >= 0) {
    pinMode(directionPin_, OUTPUT);
    setTransmitMode(false);
  }
  serial_.begin(baud, serialConfig, rxPin_, txPin_);
}

ModbusBus::Result ModbusBus::readHoldingRegisters(uint8_t slaveId,
                                                  uint16_t startRegister,
                                                  uint16_t registerCount,
                                                  uint16_t* outRegisters,
                                                  uint16_t timeoutMs,
                                                  uint8_t retries) {
  Result lastResult = Result::Timeout;
  for (uint8_t attempt = 0; attempt <= retries; ++attempt) {
    lastResult = readHoldingRegistersOnce(slaveId, startRegister, registerCount, outRegisters, timeoutMs);
    if (lastResult == Result::Ok) {
      return Result::Ok;
    }
    delay(20);
  }
  return lastResult;
}

ModbusBus::Result ModbusBus::readHoldingRegistersOnce(uint8_t slaveId,
                                                      uint16_t startRegister,
                                                      uint16_t registerCount,
                                                      uint16_t* outRegisters,
                                                      uint16_t timeoutMs) {
  if (registerCount == 0 || registerCount > 16) {
    return Result::InvalidResponse;
  }

  uint8_t request[8] = {
      slaveId,
      0x03,
      static_cast<uint8_t>(startRegister >> 8),
      static_cast<uint8_t>(startRegister & 0xFF),
      static_cast<uint8_t>(registerCount >> 8),
      static_cast<uint8_t>(registerCount & 0xFF),
      0,
      0,
  };
  const uint16_t requestCrc = crc16(request, 6);
  request[6] = static_cast<uint8_t>(requestCrc & 0xFF);
  request[7] = static_cast<uint8_t>(requestCrc >> 8);

  clearInput();
  setTransmitMode(true);
  delayMicroseconds(AppConfig::RS485_PRE_TX_DELAY_US);
  serial_.write(request, sizeof(request));
  serial_.flush();
  delayMicroseconds(AppConfig::RS485_POST_TX_DELAY_US);
  setTransmitMode(false);

  const size_t expectedLength = 5 + (2 * registerCount);
  uint8_t response[37] = {0};
  size_t received = 0;
  const uint32_t started = millis();

  while (static_cast<uint32_t>(millis() - started) < timeoutMs && received < expectedLength) {
    while (serial_.available() > 0 && received < sizeof(response)) {
      response[received++] = static_cast<uint8_t>(serial_.read());
    }

    if (received >= 5 && response[1] == (0x03 | 0x80)) {
      break;
    }

    yield();
  }

  if (received < 5) {
    return Result::Timeout;
  }

  const uint16_t responseCrc = static_cast<uint16_t>(response[received - 2]) |
                               (static_cast<uint16_t>(response[received - 1]) << 8);
  if (crc16(response, received - 2) != responseCrc) {
    return Result::CrcError;
  }

  if (response[0] != slaveId) {
    return Result::InvalidResponse;
  }

  if (response[1] == (0x03 | 0x80)) {
    return Result::ExceptionResponse;
  }

  if (response[1] != 0x03 || response[2] != registerCount * 2 || received < expectedLength) {
    return Result::InvalidResponse;
  }

  for (uint16_t i = 0; i < registerCount; ++i) {
    const size_t offset = 3 + (2 * i);
    outRegisters[i] = (static_cast<uint16_t>(response[offset]) << 8) | response[offset + 1];
  }

  return Result::Ok;
}

uint16_t ModbusBus::crc16(const uint8_t* data, size_t length) {
  uint16_t crc = 0xFFFF;
  for (size_t pos = 0; pos < length; ++pos) {
    crc ^= static_cast<uint16_t>(data[pos]);
    for (uint8_t i = 0; i < 8; ++i) {
      if ((crc & 0x0001) != 0) {
        crc >>= 1;
        crc ^= 0xA001;
      } else {
        crc >>= 1;
      }
    }
  }
  return crc;
}

void ModbusBus::setTransmitMode(bool enabled) {
  if (directionPin_ >= 0) {
    digitalWrite(directionPin_, enabled ? HIGH : LOW);
  }
}

void ModbusBus::clearInput() {
  while (serial_.available() > 0) {
    serial_.read();
  }
}

const char* ModbusBus::resultToString(Result result) {
  switch (result) {
    case Result::Ok:
      return "ok";
    case Result::Timeout:
      return "timeout";
    case Result::CrcError:
      return "crc";
    case Result::InvalidResponse:
      return "invalid";
    case Result::ExceptionResponse:
      return "exception";
    default:
      return "unknown";
  }
}
