#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <time.h>

LiquidCrystal_I2C LCD = LiquidCrystal_I2C(0x27, 16, 2);

#define NTP_SERVER     "pool.ntp.org"
#define UTC_OFFSET     0
#define UTC_OFFSET_DST 0

const int LedPin = 19;
unsigned long startTime;
const unsigned long countdownDuration = 0.5 * 60 * 1000; // 10 phút = 600000 ms
const int BuzzerPin = 18; // Chân kết nối buzzer

void spinner() {
  static int8_t counter = 0;
  const char* glyphs = "\xa1\xa5\xdb";
  LCD.setCursor(15, 1);
  LCD.print(glyphs[counter++]);
  if (counter == strlen(glyphs)) {
    counter = 0;
  }
}

void printCountdown() {
  unsigned long currentTime = millis();
  unsigned long elapsed = currentTime - startTime;

  if (elapsed < countdownDuration) {
    unsigned long remaining = countdownDuration - elapsed;
    int minutes = remaining / 60000;
    int seconds = (remaining % 60000) / 1000;

    LCD.setCursor(0, 0);
    LCD.print("Time left: ");
    LCD.print(minutes);
    LCD.print("m ");
    LCD.print(seconds);
    LCD.print("s  ");

    digitalWrite(LedPin, HIGH);
  } else {
   LCD.setCursor(0, 0);
LCD.print("Time's up!       ");
digitalWrite(LedPin, LOW);
digitalWrite(BuzzerPin, HIGH); // Bật buzzer
delay(1000);                   // Phát trong 1 giây
digitalWrite(BuzzerPin, LOW);  // Tắt buzzer

  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LedPin, OUTPUT);
  pinMode(BuzzerPin, OUTPUT);
  LCD.init();
  LCD.backlight();
  LCD.setCursor(0, 0);
  LCD.print("Connecting to ");
  LCD.setCursor(0, 1);
  LCD.print("WiFi ");

  WiFi.begin("Wokwi-GUEST", "", 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    spinner();
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  LCD.clear();
  LCD.setCursor(0, 0);
  LCD.println("Online");
  LCD.setCursor(0, 1);
  LCD.println("Starting timer...");

  configTime(UTC_OFFSET, UTC_OFFSET_DST, NTP_SERVER);
  startTime = millis(); // bắt đầu đếm thời gian
}

void loop() {
  printCountdown();
  delay(1000);
}
