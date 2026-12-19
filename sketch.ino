#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_BMP085.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);


const uint8_t RTC_ADDR = 0x68;
const uint8_t MPU_ADDR = 0x69;

Adafruit_BMP085 bmp;

// Helper: DS1307 stores numbers in BCD (Binary-Coded Decimal)
uint8_t bcdToDec(uint8_t val) {
  return ((val / 16) * 10) + (val % 16);
}

// Read HH:MM:SS from DS1307 directly over I2C
String readRTCTime() {
  Wire.beginTransmission(RTC_ADDR);
  Wire.write(0x00); // Start at seconds register
  Wire.endTransmission(false);
  Wire.requestFrom(RTC_ADDR, (uint8_t)3);

  uint8_t sec = bcdToDec(Wire.read() & 0x7F);
  uint8_t min = bcdToDec(Wire.read());
  uint8_t hr  = bcdToDec(Wire.read() & 0x3F);

  char buf[10];
  snprintf(buf, sizeof(buf), "%02d:%02d:%02d", hr, min, sec);
  return String(buf);
}

void setup() {
  Serial.begin(115200);
  Wire.begin(8, 9);        
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED init failed!");
    return;
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Flight Recorder ON");
  display.display();
  // SDA = 8, SCL = 9
  SPI.begin(11, 7, 12, 13);  // SCK = 11, MISO = 7, MOSI = 12, CS = 13

  // 1. Wake up MPU6050 (write 0 to PWR_MGMT_1 register 0x6B)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  // 2. Start BMP180 (0x77)
  if (!bmp.begin()) {
    Serial.println("BMP180 init failed!");
    return;
  }

  // 3. Start SD card and write CSV header
  if (!SD.begin(13)) {
    Serial.println("SD init failed!");
    return;
  }
  File logFile = SD.open("/log.csv", FILE_WRITE);
  if (logFile) {
    logFile.println("time,ax,ay,az,temp_C,pressure_Pa");
    logFile.close();
  }
  Serial.println("Full Flight Data Recorder running!");
}

void loop() {
  // 1. Read RTC timestamp (DS1307)
  String timestamp = readRTCTime();

  // 2. Read MPU6050 accelerometer (6 bytes starting at 0x3B)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, (uint8_t)6);

  int16_t ax = (Wire.read() << 8) | Wire.read();
  int16_t ay = (Wire.read() << 8) | Wire.read();
  int16_t az = (Wire.read() << 8) | Wire.read();

  // 3. Read BMP180 temperature (°C) and pressure (Pa)
  float tempC = bmp.readTemperature();
  int32_t pressurePa = bmp.readPressure();
    display.clearDisplay();
  display.setCursor(0, 0);
  display.println("FLIGHT DATA RECORDER");
  display.println("--------------------");
  display.print("Time: "); display.println(timestamp);
  display.print("AccX: "); display.println(ax);
  display.print("AccY: "); display.println(ay);
  display.print("AccZ: "); display.println(az);
  display.print("Temp: "); display.print(tempC, 1); display.println(" C");
  display.print("Pres: "); display.print(pressurePa); display.println(" Pa");
  display.display();


  // 4. Build CSV row
  String row = timestamp + "," + ax + "," + ay + "," + az + "," +
               String(tempC, 1) + "," + pressurePa;

  // 5. Append to /log.csv and print
  File logFile = SD.open("/log.csv", FILE_APPEND);
  if (logFile) {
    logFile.println(row);
    logFile.close();
  }
  Serial.println(row);

  delay(1000);
}
