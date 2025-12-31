#include <dummy.h>

// ================= BLYNK =================
#define BLYNK_TEMPLATE_ID "TMPL6HuAlfphQ"
#define BLYNK_TEMPLATE_NAME "Weather Monitoring System"
#define BLYNK_AUTH_TOKEN "0EX0qvtupC9em9rPcr7VBYV7TjTBg9SI"

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Wire.h>

// ================= OBJECT =================
LiquidCrystal_I2C lcd(0x27, 16, 2);
BlynkTimer timer;

// ================= WIFI =================
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Your name password";
char pass[] = "password";   // PASTIKAN TANPA SPASI

// ================= SENSOR =================
#define DHTPIN   D4
#define DHTTYPE  DHT11
DHT dht(DHTPIN, DHTTYPE);

#define RAIN_PIN A0
#define LDR_PIN  D5   // LDR DIGITAL

// ================= VARIABEL =================
float suhu, kelembapan;
int rainValue;
int lightPercent;
bool ldrStatus;
int page = 0;

// ================= SETUP =================
void setup() {
  Serial.begin(9600);
  Wire.begin(D2, D1);

  lcd.begin(16, 2);
  lcd.backlight();

  pinMode(LDR_PIN, INPUT);

  dht.begin();
  Blynk.begin(auth, ssid, pass);

  splashScreen();

  timer.setInterval(2000L, bacaSensor);
  timer.setInterval(2000L, tampilLCD);
}

// ================= SPLASH SCREEN =================
void splashScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Weather Monitoring");

  String text = " Kelompok 9 nih boss ";
  for (int pos = 0; pos < text.length() + 16; pos++) {
    lcd.setCursor(0, 1);
    for (int i = 0; i < 16; i++) {
      int idx = pos + i - 16;
      lcd.print((idx >= 0 && idx < text.length()) ? text[idx] : ' ');
    }
    delay(200);
    yield();   // WAJIB UNTUK ESP8266
  }
  lcd.clear();
}

// ================= BACA SENSOR =================
void bacaSensor() {
  suhu = dht.readTemperature();
  kelembapan = dht.readHumidity();
  if (isnan(suhu) || isnan(kelembapan)) return;

  // === RAIN SENSOR ===
  int rawRain = analogRead(RAIN_PIN);
  rainValue = map(rawRain, 400, 1023, 100, 0);
  rainValue = constrain(rainValue, 0, 100);

  // === LDR DIGITAL ===
  ldrStatus = digitalRead(LDR_PIN);
  lightPercent = (ldrStatus == HIGH) ? 20 : 80;

  // === KIRIM KE BLYNK ===
  Blynk.virtualWrite(V0, suhu);        // Suhu (°C)
  Blynk.virtualWrite(V1, kelembapan);  // Kelembapan (%)
  Blynk.virtualWrite(V3, rainValue);   // Hujan (%)
  Blynk.virtualWrite(V4, lightPercent);// Cahaya (%)
}

// ================= LCD ROTATE =================
void tampilLCD() {
  lcd.clear();

  switch (page) {
    case 0:
      lcd.setCursor(0, 0);
      lcd.print("Suhu: ");
      lcd.print(suhu);
      lcd.print(" C");

      lcd.setCursor(0, 1);
      lcd.print("Hum : ");
      lcd.print(kelembapan);
      lcd.print(" %");
      break;

    case 1:
      lcd.setCursor(0, 0);
      lcd.print("Rain: ");
      lcd.print(rainValue);
      lcd.print(" %");

      lcd.setCursor(0, 1);
      lcd.print(rainValue > 50 ? "Hujan" : "Cerah");
      break;

    case 2:
      lcd.setCursor(0, 0);
      lcd.print("Light: ");
      lcd.print(lightPercent);
      lcd.print(" %");

      lcd.setCursor(0, 1);
      lcd.print(ldrStatus ? "Gelap" : "Terang");
      break;
  }

  page++;
  if (page > 2) page = 0;
}

// ================= LOOP =================
void loop() {
  Blynk.run();
  timer.run();
}
