# ESP32 RS485 Aqua Sensor Monitor

Realtime ESP32 monitor for a shared RS485 Modbus RTU sensor bus and a local 128x64 I2C OLED display. The project uses the Arduino framework through PlatformIO, C++ modules, a minimal Modbus RTU master, and U8g2 for the display.

No Wi-Fi, MQTT, cloud, or web dashboard is enabled in this version. The code is structured so networking can be added later without changing the sensor drivers.

## Build Stack

Install PlatformIO Core, then build:

```bash
pio run
```

Upload and monitor:

```bash
pio run -t upload
pio device monitor -b 115200
```

There is also a small host-side test for register decoding logic:

```bash
g++ -std=c++17 -Iinclude tests/host/test_register_decode.cpp -o /tmp/register_decode_test
/tmp/register_decode_test
```

## Hardware

- ESP32 development board
- MAX485-style half-duplex RS485 TTL adapter
- Shared RS485 Modbus sensor bus at 9600 baud, 8N1
- 2.42" 128x64 monochrome OLED marked `2.42 OLED-IIC ver 1.1`
- Industrial sensors on their own suitable power supply

## Wiring

Text wiring diagram:

```text
ESP32 GPIO17 TX2  -> RS485 adapter DI
ESP32 GPIO16 RX2  <- RS485 adapter RO
ESP32 GPIO4       -> RS485 adapter DE and /RE tied together
ESP32 3V3 or 5V   -> RS485 adapter VCC, matching your adapter
ESP32 GND         -> RS485 adapter GND

RS485 adapter A   -> Sensor bus A
RS485 adapter B   -> Sensor bus B

ESP32 GPIO21 SDA  -> OLED SDA
ESP32 GPIO22 SCL  -> OLED SCL
ESP32 3V3         -> OLED VCC
ESP32 GND         -> OLED GND
```

RS485 labels are not always consistent. If a sensor does not respond, swap A and B.

Industrial RS485 sensors usually require their own 12-24V DC supply. Do not power them from the ESP32. Connect sensor supply 0V, RS485 adapter GND, and ESP32 GND together unless you are using an isolated RS485 adapter.

## Defaults

| Setting | Default |
| --- | --- |
| RS485 baud | 9600 |
| RS485 format | 8N1 |
| RS485 RX | GPIO16 |
| RS485 TX | GPIO17 |
| RS485 DE/RE | GPIO4 |
| OLED SDA | GPIO5 for this build, GPIO21 default in `AppConfig.h` |
| OLED SCL | GPIO18 for this build, GPIO22 default in `AppConfig.h` |
| OLED reset | none by default |
| OLED address | 0x3C |
| OLED driver | SSD1309, with compile-time SH1106 fallback |

All defaults are in [include/AppConfig.h](include/AppConfig.h).

## Sensor Map

| Sensor | ID | Baud | Registers | Decode |
| --- | ---: | ---: | --- | --- |
| pH | 1 | 9600 | pH float at 0x0000-0x0001, temp float at 0x0002-0x0003 | 32-bit IEEE float, normal word order |
| PAR | 4 | 9600 | value integer at 0x0000 | umol/m2/s |
| Illumination | 5 | 9600 | value integer at 0x0000 | lux |
| NTU turbidity | 9 | 9600 | turbidity raw at 0x0000, temp raw at 0x0001 | turbidity raw / configured divisor, temp raw / 10 C |

The pH sensor is read only at even starting registers. The code does not write any pH configuration registers.

## mbpoll Tests

pH:

```bash
mbpoll -m rtu -a 1 -b 9600 -P none -t 4:float -0 -r 0 -c 1 -1 /dev/ttyUSB0
mbpoll -m rtu -a 1 -b 9600 -P none -t 4:float -0 -r 2 -c 1 -1 /dev/ttyUSB0
```

PAR:

```bash
mbpoll -m rtu -a 4 -b 9600 -P none -t 4 -0 -r 0 -c 1 -1 /dev/ttyUSB0
```

Illumination:

```bash
mbpoll -m rtu -a 5 -b 9600 -P none -t 4 -0 -r 0 -c 1 -1 /dev/ttyUSB0
```

NTU:

```bash
mbpoll -m rtu -a 9 -b 9600 -P none -t 4 -0 -r 0 -c 2 -1 /dev/ttyUSB0
```

## Runtime Behavior

The ESP32 polls one Modbus request at a time, so there are no master-side bus collisions. Each sensor is scheduled every 2 seconds:

- pH every 2 seconds
- NTU every 2 seconds
- PAR every 2 seconds
- lux every 2 seconds

Each read uses a 500 ms timeout and one retry by default. On failure, the last valid value is retained, `lastReadOk` becomes false, and the failure counter increments. Values older than `STALE_AFTER_MS` are displayed as stale.

Serial output includes a readable status line and compact JSON:

```json
{"ph":6.52,"ph_temp_c":24.3,"ntu":12.4,"ntu_temp_c":24.1,"par":350,"lux":12000,"errors":{"ph":0,"ph_temp_c":0,"ntu":0,"ntu_temp_c":0,"par":0,"lux":0},"status":{"ph":"ok","ntu":"ok","par":"ok","lux":"ok"}}
```

## OLED Display

The OLED refreshes about once per second using U8g2 full-buffer rendering to avoid flicker. The display alternates pages:

- Page 1: pH, pH temperature, NTU, NTU temperature, status
- Page 2: PAR, lux, compact per-sensor status

The default driver is SSD1309. If your 2.42" module behaves like SH1106, change the build flag:

```ini
build_flags =
  -std=gnu++17
  -Wall
  -Wextra
  -DAPP_OLED_DRIVER=APP_OLED_DRIVER_SH1106
```

## Changing Pins, IDs, Scaling, and Timing

Edit [include/AppConfig.h](include/AppConfig.h):

- `RS485_RX_PIN`, `RS485_TX_PIN`, `RS485_DE_RE_PIN`
- `I2C_SDA_PIN`, `I2C_SCL_PIN`, `OLED_I2C_ADDRESS`
- `OLED_RESET_PIN`, or `-DAPP_OLED_RESET_PIN=<gpio>` in `platformio.ini`
- `PH_SENSOR_ID`, `PAR_SENSOR_ID`, `LUX_SENSOR_ID`, `NTU_SENSOR_ID`
- `PH_POLL_MS`, `NTU_POLL_MS`, `PAR_POLL_MS`, `LUX_POLL_MS`
- `MODBUS_TIMEOUT_MS`, `MODBUS_RETRIES`
- `PH_FLOAT_WORD_SWAP`
- `NTU_TURBIDITY_DIVISOR`

NTU turbidity divisor guide:

| Model range | Divisor |
| --- | ---: |
| 0-50 NTU | 100.0 |
| 0-200 NTU | 10.0 |
| 0-1000 NTU | 10.0 |
| 0-4000 NTU | 1.0 |

The default is `10.0`.

Some LilyGO boards with an onboard OLED use a dedicated OLED reset line, commonly GPIO16. If your boot log says `I2C scan: no devices found`, check the board schematic and set `APP_OLED_RESET_PIN` if needed. Do not reuse the same GPIO for OLED reset and RS485 RX; move `APP_RS485_RX_PIN` to another suitable UART-capable GPIO if the OLED reset is GPIO16.

This project's current `platformio.ini` overrides the OLED I2C pins for the external module wiring in use here:

```ini
-DAPP_I2C_SDA_PIN=5
-DAPP_I2C_SCL_PIN=18
```

## Code Layout

```text
platformio.ini
include/
  AppConfig.h
  ModbusSensor.h
  RegisterDecode.h
  SensorValue.h
src/
  main.cpp
  ModbusBus.h / ModbusBus.cpp
  DisplayManager.h / DisplayManager.cpp
  sensors/
    PhSensor.h / PhSensor.cpp
    NtuSensor.h / NtuSensor.cpp
    ParSensor.h / ParSensor.cpp
    LuxSensor.h / LuxSensor.cpp
tests/host/
  test_register_decode.cpp
```

`ModbusBus` implements function 0x03 read-holding-registers, CRC16 validation, timeout handling, and MAX485 DE/RE control. Sensor drivers only know their Modbus ID, registers, scaling, and polling interval.
