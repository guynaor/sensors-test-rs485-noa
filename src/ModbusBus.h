#pragma once

#include <Arduino.h>

class ModbusBus {
 public:
  enum class Result : uint8_t {
    Ok,
    Timeout,
    CrcError,
    InvalidResponse,
    ExceptionResponse
  };

  ModbusBus(HardwareSerial& serial, int rxPin, int txPin, int directionPin);

  void begin(uint32_t baud, uint32_t serialConfig);
  Result readHoldingRegisters(uint8_t slaveId,
                              uint16_t startRegister,
                              uint16_t registerCount,
                              uint16_t* outRegisters,
                              uint16_t timeoutMs,
                              uint8_t retries);

  static const char* resultToString(Result result);

 private:
  Result readHoldingRegistersOnce(uint8_t slaveId,
                                  uint16_t startRegister,
                                  uint16_t registerCount,
                                  uint16_t* outRegisters,
                                  uint16_t timeoutMs);
  static uint16_t crc16(const uint8_t* data, size_t length);
  void setTransmitMode(bool enabled);
  void clearInput();

  HardwareSerial& serial_;
  int rxPin_;
  int txPin_;
  int directionPin_;
};

