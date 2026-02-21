#define BLYNK_TEMPLATE_ID "TMPL3RfWCj_kz"
#define BLYNK_TEMPLATE_NAME "iot app"
#define BLYNK_AUTH_TOKEN "4Edne0FQquzHsi1wF8QW8yogRemqL1D4"

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

char ssid[] = "karan";
char pass[] = "12345678";

#define IR1 25
#define IR2 26
#define IR3 27

// Change this if scanner shows different address (0x27 or 0x3F common)
LiquidCrystal_I2C lcd(0x27, 16, 2);

BlynkTimer timer;

int toFull(int raw) {
  // Most IR modules: LOW = object detected
  return (raw == LOW) ? 1 : 0;   // 1=FULL, 0=EMPTY
}

void sendData() {
  int s1 = toFull(digitalRead(IR1));
  int s2 = toFull(digitalRead(IR2));
  int s3 = toFull(digitalRead(IR3));

  // Blynk
  Blynk.virtualWrite(V0, s1);
  Blynk.virtualWrite(V1, s2);
  Blynk.virtualWrite(V2, s3);

  // LCD
  lcd.setCursor(0, 0);
  lcd.print("1:");
  lcd.print(s1 ? "Full " : "Emp  ");
  lcd.print("2:");
  lcd.print(s2 ? "Full" : "Emp ");

  lcd.setCursor(0, 1);
  lcd.print("3:");
  lcd.print(s3 ? "Full " : "Emp  ");
  lcd.print("WiFi:");
  lcd.print(WiFi.isConnected() ? "OK " : "NO ");

  // Serial
  Serial.print("S1="); Serial.print(s1);
  Serial.print(" S2="); Serial.print(s2);
  Serial.print(" S3="); Serial.println(s3);
}

void setup() {
  Serial.begin(115200);

  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  pinMode(IR3, INPUT);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Connecting...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(400L, sendData);
}

void loop() {
  Blynk.run();
  timer.run();
}
