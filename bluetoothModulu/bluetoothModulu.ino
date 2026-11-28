#include <SoftwareSerial.h>

// Bluetooth Modülü Bağlantısı: Arduino Pin 2 (RX), Pin 3 (TX)
SoftwareSerial mySerial(2, 3); 

// Motor Pin Tanımlamaları
#define sol_motor_1 A0
#define sol_motor_2 A1
#define sag_motor_1 A3
#define sag_motor_2 A4
#define sol_motor_en 6  // PWM Hız Pini
#define sag_motor_en 5  // PWM Hız Pini

void setup() {
  // Motor pinlerini çıkış olarak ayarla
  pinMode(sol_motor_1, OUTPUT);
  pinMode(sol_motor_2, OUTPUT);
  pinMode(sag_motor_1, OUTPUT);
  pinMode(sag_motor_2, OUTPUT);
  pinMode(sol_motor_en, OUTPUT);
  pinMode(sag_motor_en, OUTPUT);

  // Haberleşmeyi başlat
  Serial.begin(9600);
  mySerial.begin(9600);
  
  Serial.println("Simulasyon Sistemi Hazir! Veri bekleniyor...");
}

void loop() {
  if (mySerial.available()) {
    // Mobilden gelen veriyi oku (Format: "X,Y,Hiz\n")
    String data = mySerial.readStringUntil('\n');
    
    // Virgüllerin yerini bul
    int firstComma = data.indexOf(',');
    int secondComma = data.lastIndexOf(',');
    
    if (firstComma != -1 && secondComma != -1) {
      // String veriyi sayılara dönüştür
      int xVal = data.substring(0, firstComma).toInt();
      int yVal = data.substring(firstComma + 1, secondComma).toInt();
      int maxLimit = data.substring(secondComma + 1).toInt();

      // Hız Limitini Uygula (Scaling)
      // maxLimit mobildeki pedallardan gelir (0-255)
      float katsayi = maxLimit / 255.0;
      int finalY = yVal * katsayi;
      int finalX = xVal * katsayi;

      int solHiz, sagHiz;

      // Sürüş Mantığı ve Geri Vites Düzeltmesi
      if (finalY >= 0) {
        // İleri giderken normal diferansiyel sürüş
        solHiz = finalY + finalX;
        sagHiz = finalY - finalX;
      } else {
        // Geri giderken X (sağ-sol) eksenini ters çevir (Gerçekçi sürüş için)
        solHiz = finalY - finalX;
        sagHiz = finalY + finalX;
      }

      // Değerleri PWM sınırları içinde tut (-255, 255)
      solHiz = constrain(solHiz, -255, 255);
      sagHiz = constrain(sagHiz, -255, 255);

      // Motorları sür
      motorSur(solHiz, sagHiz);

      // Hata ayıklama için Serial Monitöre yazdır (İsteğe bağlı)
      /*
      Serial.print("Limit: "); Serial.print(maxLimit);
      Serial.print(" | Sol: "); Serial.print(solHiz);
      Serial.print(" Sag: "); Serial.println(sagHiz);
      */
    }
  }
}

// Motor sürme fonksiyonu
void motorSur(int sol, int sag) {
  // SOL MOTOR
  if (sol > 15) { // İleri (Deadzone eklendi)
    digitalWrite(sol_motor_1, LOW);
    digitalWrite(sol_motor_2, HIGH);
    analogWrite(sol_motor_en, sol);
  } else if (sol < -15) { // Geri
    digitalWrite(sol_motor_1, HIGH);
    digitalWrite(sol_motor_2, LOW);
    analogWrite(sol_motor_en, abs(sol));
  } else { // Dur
    digitalWrite(sol_motor_1, LOW);
    digitalWrite(sol_motor_2, LOW);
    analogWrite(sol_motor_en, 0);
  }

  // SAĞ MOTOR
  if (sag > 15) { // İleri
    digitalWrite(sag_motor_1, LOW);
    digitalWrite(sag_motor_2, HIGH);
    analogWrite(sag_motor_en, sag);
  } else if (sag < -15) { // Geri
    digitalWrite(sag_motor_1, HIGH);
    digitalWrite(sag_motor_2, LOW);
    analogWrite(sag_motor_en, abs(sag));
  } else { // Dur
    digitalWrite(sag_motor_1, LOW);
    digitalWrite(sag_motor_2, LOW);
    analogWrite(sag_motor_en, 0);
  }
}