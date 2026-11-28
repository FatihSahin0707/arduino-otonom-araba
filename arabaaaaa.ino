#include <SoftwareSerial.h>

// Motor Pin Tanımlamaları
#define sol_motor_geri A0
#define sol_motor_ileri A1
#define sag_motor_geri A3
#define sag_motor_ileri A4
#define sol_motor_en 6
#define sag_motor_en 5

// Ultrasonik Sensör Pinleri
#define on_trig 3
#define on_echo 7
#define arka_trig 8
#define arka_echo 9
#define sag_trig 10
#define sag_echo 11
#define sol_trig 12
#define sol_echo 13

// Robotun şu anki modu: 'F' = İleri, 'B' = Geri
char mod = 'F'; 

void setup() {
  // Motor Çıkışları
  pinMode(sol_motor_geri, OUTPUT);
  pinMode(sol_motor_ileri, OUTPUT);
  pinMode(sag_motor_geri, OUTPUT);
  pinMode(sag_motor_ileri, OUTPUT);
  pinMode(sol_motor_en, OUTPUT);
  pinMode(sag_motor_en, OUTPUT);

  // Sensör Giriş/Çıkışları
  pinMode(on_trig, OUTPUT);
  pinMode(on_echo, INPUT);
  pinMode(arka_trig, OUTPUT);
  pinMode(arka_echo, INPUT);
  pinMode(sag_trig, OUTPUT);
  pinMode(sag_echo, INPUT);
  pinMode(sol_trig, OUTPUT);
  pinMode(sol_echo, INPUT);

  // Hız ayarı (0-255 arası)
  analogWrite(sol_motor_en, 120); // Biraz artırdım daha kararlı kalkış için
  analogWrite(sag_motor_en, 120);

  Serial.begin(9600);
}

// --- Hareket Fonksiyonları ---
void ileri() {
  digitalWrite(sol_motor_geri, LOW);
  digitalWrite(sol_motor_ileri, HIGH);
  digitalWrite(sag_motor_geri, LOW);
  digitalWrite(sag_motor_ileri, HIGH);
}

void geri() {
  digitalWrite(sol_motor_geri, HIGH);
  digitalWrite(sol_motor_ileri, LOW);
  digitalWrite(sag_motor_geri, HIGH);
  digitalWrite(sag_motor_ileri, LOW);
}

void dur() {
  digitalWrite(sol_motor_geri, LOW);
  digitalWrite(sol_motor_ileri, LOW);
  digitalWrite(sag_motor_geri, LOW);
  digitalWrite(sag_motor_ileri, LOW);
}

// --- Mesafe Ölçüm Fonksiyonu ---
long mesafeOku(uint8_t trigPin, uint8_t echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Timeout süresini 30000 civarında tutmak yeterlidir (yaklaşık 5 metre)
  long duration = pulseIn(echoPin, HIGH, 30000); 
  long distance = (duration / 2) / 29.1;
  
  if (distance <= 0) return 400; // Sinyal gelmezse engeli uzakta say
  return distance;
}

void loop() {
  // Tüm sensörlerden verileri alalım
  long front_cm = mesafeOku(on_trig, on_echo);
  delay(15); // Sensörler arası sinyal karışmasını önlemek için kısa bekleme
  long back_cm  = mesafeOku(arka_trig, arka_echo);
  delay(15);
  long right_cm = mesafeOku(sag_trig, sag_echo);
  delay(15);
  long left_cm  = mesafeOku(sol_trig, sol_echo);

  // Seri Port İzleme
  Serial.print("F: "); Serial.print(front_cm);
  Serial.print(" | B: "); Serial.print(back_cm);
  Serial.print(" | R: "); Serial.print(right_cm);
  Serial.print(" | L: "); Serial.println(left_cm);

  // --- Otonom Mantık ---
  if (mod == 'F') { 
    // İleri giderken önünde engel varsa VEYA yanlardan çok daralmışsa geri dön
    if ((front_cm < 15 && front_cm > 0) || right_cm < 5 || left_cm < 5) { 
      dur();
      delay(500); 
      mod = 'B';  
    } 
    else {
      ileri();
    }
  }

  else if (mod == 'B') {      
    // Geri giderken arkasında engel varsa VEYA yanlardan çok daralmışsa ileri dön
    if ((back_cm < 15 && back_cm > 0) || right_cm < 5 || left_cm < 5) { 
      dur();
      delay(500);
      mod = 'F'; 
    } 
    else {
      geri(); 
    }
  }
}