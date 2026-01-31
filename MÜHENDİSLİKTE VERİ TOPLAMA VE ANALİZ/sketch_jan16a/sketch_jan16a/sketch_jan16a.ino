#include <Servo.h>
#include <LiquidCrystal.h>

// Pin tanımlamaları
#define LDR_PIN A0
#define LASER_PIN 6
#define LED_PIN 13
#define BUZZER_PIN 7
#define SERVO_PIN 10
#define TRIG_PIN 8
#define ECHO_PIN 9

Servo myServo; // Servo motor nesnesi
LiquidCrystal lcd(12, 11, 5, 4, 3, 2); // LCD pinleri

void setup() {
  Serial.begin(9600); // Seri iletişim başlat
  pinMode(LASER_PIN, OUTPUT); 
  pinMode(LED_PIN, OUTPUT); 
  pinMode(BUZZER_PIN, OUTPUT); 
  pinMode(TRIG_PIN, OUTPUT); 
  pinMode(ECHO_PIN, INPUT);

  myServo.attach(SERVO_PIN);
  digitalWrite(LASER_PIN, HIGH); // Lazer aktif

  lcd.begin(16, 2); 
  lcd.print("Sistem Basliyor");
  delay(2000);
  lcd.clear();
}

void loop() {
  int ldrValue = analogRead(LDR_PIN); // LDR değerini oku
  long distance = measureDistance();  // Mesafeyi ölç

  // Lazer ışığı kesilirse
  if (ldrValue < 800) {
    digitalWrite(LED_PIN, HIGH);    // LED'i yak
    digitalWrite(BUZZER_PIN, HIGH); // Buzzer'ı çal
    lcd.setCursor(0, 0);
    lcd.print("TEHDIT ALGILANDI");

    // Servo motor hareketi
    for (int angle = 0; angle <= 180; angle += 10) {
      myServo.write(angle);
      delay(50);
    }
    for (int angle = 180; angle >= 0; angle -= 10) {
      myServo.write(angle);
      delay(50);
    }
  } else {
    digitalWrite(LED_PIN, LOW);    // LED'i kapat
    digitalWrite(BUZZER_PIN, LOW); // Buzzer'ı kapat
    lcd.setCursor(0, 0);
    lcd.print("SISTEM GUVENLI  ");
    myServo.write(0); // Servo başlangıç pozisyonu
  }

  // LCD'de Mesafe ve LDR değerlerini göster
  lcd.setCursor(0, 1);
  lcd.print("LDR: ");
  lcd.print(ldrValue);
  lcd.print(" M:");
  lcd.print(distance);
  lcd.print("cm");

  // Seri monitöre veri gönder
  if (Serial.available() > 0) {
    char command = Serial.read();
    if (command == 'L') { // LDR değerini iste
      Serial.println(ldrValue);
    } else if (command == 'D') { // Mesafe sensörü verisini iste
      Serial.println(distance);
    }
  }

  delay(500);
}

// HC-SR04 mesafe ölçüm fonksiyonu
long measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = (duration / 2) / 29.1; // Mesafeyi cm cinsinden hesapla
  return distance;
}
