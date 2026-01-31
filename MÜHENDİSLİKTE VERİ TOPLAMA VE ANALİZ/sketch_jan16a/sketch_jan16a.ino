#include <Servo.h>
#include <LiquidCrystal.h>

// Pin tanımlamaları
#define LDR_PIN A0            // LDR'nin bağlı olduğu analog pin
#define LASER_PIN 6           // Lazer modülünün bağlı olduğu dijital pin
#define LED_PIN 13            // Uyarı LED'inin bağlı olduğu dijital pin
#define BUZZER_PIN 7          // Buzzer'ın bağlı olduğu dijital pin
#define SERVO_PIN 10          // Servo motorun bağlı olduğu dijital pin
#define TRIG_PIN 8            // HC-SR04 Trig pini
#define ECHO_PIN 9            // HC-SR04 Echo pini

Servo myServo; // Servo motor nesnesi
LiquidCrystal lcd(12, 11, 5, 4, 3, 2); // LCD pinleri

void setup() {
  // Seri iletişim başlatma
  Serial.begin(9600);

  // Pin modlarını ayarla
  pinMode(LASER_PIN, OUTPUT); 
  pinMode(LED_PIN, OUTPUT); 
  pinMode(BUZZER_PIN, OUTPUT); 
  pinMode(TRIG_PIN, OUTPUT); 
  pinMode(ECHO_PIN, INPUT);

  // Servo motoru başlat
  myServo.attach(SERVO_PIN);

  // Lazer aktif hale getir
  digitalWrite(LASER_PIN, HIGH);

  // LCD'yi başlat
  lcd.begin(16, 2); 
  lcd.print("Sistem Basliyor");
  delay(2000);
  lcd.clear();
}

void loop() {
  int ldrValue = analogRead(LDR_PIN); // LDR değerini oku
  long distance = measureDistance(); // Mesafeyi ölç

  if (ldrValue < 800) { // LDR değeri 600'ün altındaysa tehdit algılanır
    digitalWrite(LED_PIN, HIGH);         // LED'i yak
    digitalWrite(BUZZER_PIN, HIGH);      // Buzzer'ı çal

    // Servo motor sürekli döner
    for (int angle = 0; angle <= 180; angle += 10) {
      myServo.write(angle);
      delay(50);
    }
    for (int angle = 180; angle >= 0; angle -= 10) {
      myServo.write(angle);
      delay(50);
    }

    // LCD'de tehdit mesajı göster
    lcd.setCursor(0, 0);
    lcd.print("TEHDIT ALGILANDI");

  } else { // LDR değeri 600'ün üstündeyse sistem güvenli
    digitalWrite(LED_PIN, LOW);          // LED kapalı
    digitalWrite(BUZZER_PIN, LOW);       // Buzzer kapalı
    myServo.write(0);                    // Servo motor başlangıç pozisyonunda

    // LCD'de güvenli mesajı göster
    lcd.setCursor(0, 0);
    lcd.print("SISTEM GUVENLI  ");
  }

  // LCD'de Mesafe ve LDR değerlerini göster
  lcd.setCursor(0, 1);
  lcd.print("LDR: ");
  lcd.print(ldrValue);
  lcd.print(" M:");
  lcd.print(distance);
  lcd.print("cm");

  // Seri monitörde değerleri yazdır
  Serial.print("LDR: ");
  Serial.print(ldrValue);
  Serial.print(" | Mesafe: ");
  Serial.println(distance);

  delay(500); // Kısa bir bekleme
}

// HC-SR04 mesafe ölçüm fonksiyonu
long measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH); // Echo sinyal süresini ölç
  long distance = (duration / 2) / 29.1;  // Mesafeyi cm cinsinden hesapla
  return distance;
}