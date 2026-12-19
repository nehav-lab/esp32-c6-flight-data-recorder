ESP32-C6 Flight Data Recorder (Black Box)

A simulated multi-peripheral flight data recorder built on ESP32-C6 in Wokwi. Samples real-time acceleration, barometric pressure, temperature, and RTC timestamps every second, displays live telemetry on an OLED screen, and logs CSV rows to a microSD card.

Live Simulation
- Wokwi Project: https://wokwi.com/projects/482098173162123265

Hardware & Bus Architecture
- Microcontroller: ESP32-C6
- Shared I2C Bus (`GPIO 8` SDA / `GPIO 9` SCL):
  - `0x3C` — 0.96" SSD1306 128x64 OLED Display
  - `0x68` — DS1307 Real-Time Clock (RTC)
  - `0x69` — MPU6050 6-Axis IMU (`AD0` pulled to `3V3` to avoid address collision with DS1307)
  - `0x77` — BMP180 Barometric Pressure & Temperature Sensor
- SPI Bus:
  - microSD Card Module (`SCK: GPIO 11`, `MISO/DO: GPIO 7`, `MOSI/DI: GPIO 12`, `CS: GPIO 13`)

Data Format (`/log.csv`)
time,ax,ay,az,temp_C,pressure_Pa
14:47:10,1638,23756,16384,57.9,64250
14:47:11,1638,23756,16384,57.9,64250
