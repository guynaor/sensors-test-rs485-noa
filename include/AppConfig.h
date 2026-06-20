#pragma once

#include <Arduino.h>

namespace AppConfig {

static constexpr uint32_t SERIAL_BAUD = 115200;

static constexpr uint32_t MODBUS_BAUD = 9600;
static constexpr uint32_t MODBUS_SERIAL_CONFIG = SERIAL_8N1;
#ifndef APP_RS485_RX_PIN
#define APP_RS485_RX_PIN 16
#endif
#ifndef APP_RS485_TX_PIN
#define APP_RS485_TX_PIN 17
#endif
#ifndef APP_RS485_DE_RE_PIN
#define APP_RS485_DE_RE_PIN 4
#endif
#ifndef APP_RS485_ENABLE_PIN
#define APP_RS485_ENABLE_PIN -1
#endif
#ifndef APP_RS485_ENABLE_ACTIVE_HIGH
#define APP_RS485_ENABLE_ACTIVE_HIGH 1
#endif
#ifndef APP_RS485_SHUTDOWN_PIN
#define APP_RS485_SHUTDOWN_PIN -1
#endif
#ifndef APP_RS485_SHUTDOWN_ACTIVE_HIGH
#define APP_RS485_SHUTDOWN_ACTIVE_HIGH 1
#endif
#ifndef APP_RS485_BOOST_ENABLE_PIN
#define APP_RS485_BOOST_ENABLE_PIN -1
#endif
#ifndef APP_RS485_BOOST_ACTIVE_HIGH
#define APP_RS485_BOOST_ACTIVE_HIGH 1
#endif

static constexpr int RS485_RX_PIN = APP_RS485_RX_PIN;
static constexpr int RS485_TX_PIN = APP_RS485_TX_PIN;
static constexpr int RS485_DE_RE_PIN = APP_RS485_DE_RE_PIN;
static constexpr int RS485_ENABLE_PIN = APP_RS485_ENABLE_PIN;
static constexpr bool RS485_ENABLE_ACTIVE_HIGH = APP_RS485_ENABLE_ACTIVE_HIGH;
static constexpr int RS485_SHUTDOWN_PIN = APP_RS485_SHUTDOWN_PIN;
static constexpr bool RS485_SHUTDOWN_ACTIVE_HIGH = APP_RS485_SHUTDOWN_ACTIVE_HIGH;
static constexpr int RS485_BOOST_ENABLE_PIN = APP_RS485_BOOST_ENABLE_PIN;
static constexpr bool RS485_BOOST_ACTIVE_HIGH = APP_RS485_BOOST_ACTIVE_HIGH;

#ifndef APP_MODBUS_TIMEOUT_MS
#define APP_MODBUS_TIMEOUT_MS 1000
#endif
#ifndef APP_MODBUS_RETRIES
#define APP_MODBUS_RETRIES 1
#endif
static constexpr uint16_t MODBUS_TIMEOUT_MS = APP_MODBUS_TIMEOUT_MS;
static constexpr uint8_t MODBUS_RETRIES = APP_MODBUS_RETRIES;
static constexpr uint16_t RS485_PRE_TX_DELAY_US = 1000;
static constexpr uint16_t RS485_POST_TX_DELAY_US = 2500;

#ifndef APP_I2C_SDA_PIN
#define APP_I2C_SDA_PIN 21
#endif
#ifndef APP_I2C_SCL_PIN
#define APP_I2C_SCL_PIN 22
#endif
#ifndef APP_OLED_RESET_PIN
#define APP_OLED_RESET_PIN -1
#endif
#ifndef APP_OLED_I2C_CLOCK_HZ
#define APP_OLED_I2C_CLOCK_HZ 100000
#endif
#ifndef APP_OLED_BOOT_HOLD_MS
#define APP_OLED_BOOT_HOLD_MS 2500
#endif

static constexpr int I2C_SDA_PIN = APP_I2C_SDA_PIN;
static constexpr int I2C_SCL_PIN = APP_I2C_SCL_PIN;
static constexpr int OLED_RESET_PIN = APP_OLED_RESET_PIN;
static constexpr uint8_t OLED_I2C_ADDRESS = 0x3C;
static constexpr uint32_t OLED_I2C_CLOCK_HZ = APP_OLED_I2C_CLOCK_HZ;
static constexpr uint32_t OLED_BOOT_HOLD_MS = APP_OLED_BOOT_HOLD_MS;
#ifndef APP_OLED_REFRESH_MS
#define APP_OLED_REFRESH_MS 500
#endif
#ifndef APP_PH_RAW_DIAGNOSTIC
#define APP_PH_RAW_DIAGNOSTIC 0
#endif
#ifndef APP_MODBUS_ID_SCAN
#define APP_MODBUS_ID_SCAN 0
#endif
static constexpr uint32_t DISPLAY_REFRESH_MS = APP_OLED_REFRESH_MS;
static constexpr uint32_t DISPLAY_PAGE_MS = 5000;
static constexpr bool PH_RAW_DIAGNOSTIC = APP_PH_RAW_DIAGNOSTIC;
static constexpr bool MODBUS_ID_SCAN = APP_MODBUS_ID_SCAN;

// OLED driver choices. 2.42" I2C modules are commonly SSD1309, but the
// matching U8g2 init sequence can vary by PCB.
#define APP_OLED_DRIVER_SSD1309_NONAME0 0
#define APP_OLED_DRIVER_SSD1309_NONAME2 1
#define APP_OLED_DRIVER_SH1106 2
#define APP_OLED_DRIVER_SSD1306 3
#define APP_OLED_DRIVER_SSD1305_ADAFRUIT 4
#define APP_OLED_DRIVER_SSD1305_RAYSTAR 5
#define APP_OLED_DRIVER_SSD1312 6
#define APP_OLED_DRIVER_SSD1315 7
#define APP_OLED_DRIVER_SSD1325_NHD 8
#ifndef APP_OLED_DRIVER
#define APP_OLED_DRIVER APP_OLED_DRIVER_SSD1309_NONAME0
#endif

// Sensor Modbus IDs.
#ifndef APP_PH_SENSOR_ID
#define APP_PH_SENSOR_ID 1
#endif
#ifndef APP_PAR_SENSOR_ID
#define APP_PAR_SENSOR_ID 4
#endif
#ifndef APP_LUX_SENSOR_ID
#define APP_LUX_SENSOR_ID 5
#endif
#ifndef APP_NTU_SENSOR_ID
#define APP_NTU_SENSOR_ID 9
#endif
static constexpr uint8_t PH_SENSOR_ID = APP_PH_SENSOR_ID;
static constexpr uint8_t PAR_SENSOR_ID = APP_PAR_SENSOR_ID;
static constexpr uint8_t LUX_SENSOR_ID = APP_LUX_SENSOR_ID;
static constexpr uint8_t NTU_SENSOR_ID = APP_NTU_SENSOR_ID;

// Holding register addresses.
#ifndef APP_PH_REGISTER_PH
#define APP_PH_REGISTER_PH 0x0000
#endif
#ifndef APP_PH_REGISTER_TEMP_C
#define APP_PH_REGISTER_TEMP_C 0x0002
#endif
#ifndef APP_PAR_REGISTER_VALUE
#define APP_PAR_REGISTER_VALUE 0x0000
#endif
#ifndef APP_LUX_REGISTER_VALUE
#define APP_LUX_REGISTER_VALUE 0x0000
#endif
#ifndef APP_NTU_REGISTER_TURBIDITY
#define APP_NTU_REGISTER_TURBIDITY 0x0000
#endif
static constexpr uint16_t PH_REGISTER_PH = APP_PH_REGISTER_PH;
static constexpr uint16_t PH_REGISTER_TEMP_C = APP_PH_REGISTER_TEMP_C;
static constexpr uint16_t PAR_REGISTER_VALUE = APP_PAR_REGISTER_VALUE;
static constexpr uint16_t LUX_REGISTER_VALUE = APP_LUX_REGISTER_VALUE;
static constexpr uint16_t NTU_REGISTER_TURBIDITY = APP_NTU_REGISTER_TURBIDITY;

// Polling intervals.
static constexpr uint32_t PH_POLL_MS = 2000;
static constexpr uint32_t NTU_POLL_MS = 2000;
static constexpr uint32_t PAR_POLL_MS = 2000;
static constexpr uint32_t LUX_POLL_MS = 2000;
static constexpr uint32_t STATUS_PRINT_MS = 2000;
static constexpr uint32_t STALE_AFTER_MS = 10000;

// pH float word order. Default matches: mbpoll -t 4:float -0 -r 0.
#ifndef APP_PH_FLOAT_WORD_SWAP
#define APP_PH_FLOAT_WORD_SWAP 0
#endif
static constexpr bool PH_FLOAT_WORD_SWAP = APP_PH_FLOAT_WORD_SWAP;

// CWT-WQS-TUR scaling. Change to 100.0 for 0-50 NTU, 10.0 for 0-200/1000,
// or 1.0 for 0-4000 NTU model variants.
static constexpr float NTU_TURBIDITY_DIVISOR = 10.0f;
static constexpr float NTU_TEMPERATURE_DIVISOR = 10.0f;

static constexpr bool SERIAL_JSON_ENABLED = true;

}  // namespace AppConfig
