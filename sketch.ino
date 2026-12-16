#include <DHT.h>
#include <LiquidCrystal.h>

#define DHTPIN 2
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal lcd(12, 11, 5, 4, 3, 6);

#define LED_PIN 7
#define BUZZER_PIN 8

const float BATAS_SUHU = 50.0;

void setup() {
  Serial.begin(9600);

  dht.begin();
  lcd.begin(16, 2);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);

  lcd.setCursor(0, 0);
  lcd.print("FIRE DETECTOR");
  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);
  lcd.clear();
}

void loop() {

  float suhu = dht.readTemperature();
  float kelembapan = dht.readHumidity();

  if (isnan(suhu) || isnan(kelembapan)) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!");

    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);

    delay(2000);
    return;
  }

  lcd.setCursor(0, 0);
  lcd.print("Suhu: ");
  lcd.print(suhu, 1);
  lcd.print((char)223);
  lcd.print("C   ");

  lcd.setCursor(0, 1);
  lcd.print("Humidity: ");
  lcd.print(kelembapan, 0);
  lcd.print("%   ");

  if (suhu >= BATAS_SUHU) {

    digitalWrite(LED_PIN, HIGH);

    tone(BUZZER_PIN, 1000);

    Serial.println("PERINGATAN SUHU TINGGI!");

  } else {

    digitalWrite(LED_PIN, LOW);

    noTone(BUZZER_PIN);

    Serial.println("Suhu Normal");
  }

  delay(2000);
}
