#include <SoftwareSerial.h>
SoftwareSerial mySerial(2, 3); // RX, TX
char data;

#define sol_motor_geri A0
#define sol_motor_ileri A1
#define sag_motor_geri A3
#define sag_motor_ileri A4
#define sol_motor_en 4
#define sag_motor_en 5

//triger pinleri her yön için isimlendirmesiyle.
#define on_trig 6
#define on_echo 7

#define arka_trig 8
#define arka_echo 9

#define sag_trig 10
#define sag_echo 11

#define sol_trig 12
#define sol_echo 13
 
void setup() {
pinMode(A0,OUTPUT);  //Sol Motor Geri
pinMode(A1,OUTPUT);   //Sol Motor ileri
pinMode(A3,OUTPUT);   //Sağ Motor geri
pinMode(A4,OUTPUT);   //Sağ Motor ileri
pinMode(4,OUTPUT);   //Sağ Motor EN
pinMode(5,OUTPUT);   //Sol Motor EN

pinMode(6,OUTPUT);   //Ön TrigPin
pinMode(7,INPUT);   //Ön EchoPin
pinMode(8,OUTPUT);   //Arka TrigPin
pinMode(9,INPUT);   //Arka EchoPin
pinMode(10,OUTPUT);   //Sag TrigPin
pinMode(11,INPUT);   //Sag EchoPin
pinMode(12,OUTPUT);   //Sol TrigPin
pinMode(13,INPUT);   //Sol EchoPin

//Gücün Motor pinlere degil de direkt enable pinine verilmesi dikkatimi çekti
analogWrite(4,80);
analogWrite(5,80);
//Şu an motor 4 pini mesela (Write maks 255 oldugundan)
// (80/255)x100 den gücünün sadece %31 ini kullanıyor.
// %50 ye çekmeyi düşündüm ama arduino ne kadar güç çekiyor, ve maks ne kadar çekebilir gibi bilgilere sahip degilim.
// 80 degeri ise düşük görünüyor bence 126 olsa olur ama sonuçlarını bilmiyorum,
//siz bu 80'i hesaplayarak mı karar verdiniz onu da bilmiyorum, o yüzden dokunmuyorum şimdilik.

Serial.begin(9600);
mySerial.begin(9600);
}

void geri(){

  digitalWrite(sol_motor_geri, HIGH);
  digitalWrite(sol_motor_ileri, LOW);
  digitalWrite(sag_motor_geri, HIGH);
  digitalWrite(sag_motor_ileri, LOW);
  
}

void sol(){


  digitalWrite(sol_motor_geri, LOW);
  digitalWrite(sol_motor_ileri, LOW);
  digitalWrite(sag_motor_geri, LOW);
  digitalWrite(sag_motor_ileri, HIGH);

  
}

void sag(){

  

  digitalWrite(sol_motor_geri, LOW);
  digitalWrite(sol_motor_ileri, HIGH);
  digitalWrite(sag_motor_geri, LOW);
  digitalWrite(sag_motor_ileri, LOW);
  
}

void ileri(){
  
  digitalWrite(sol_motor_geri, LOW);
  digitalWrite(sol_motor_ileri, HIGH);
  digitalWrite(sag_motor_geri, LOW);
  digitalWrite(sag_motor_ileri, HIGH);
  
}

void dur(){

  digitalWrite(sol_motor_geri, LOW);
  digitalWrite(sol_motor_ileri, LOW);
  digitalWrite(sag_motor_geri, LOW);
  digitalWrite(sag_motor_ileri, LOW);
  
}

//girilen triger ve echo pinine göre okuma yapar.
//hem girilen triger ve echo çalışsın diye
//hem de cross problemi yani birbirlerinin trigerini okuyup sinyal geldi sanmasınlar diye böyle yaptım.
long mesafeOku(uint8_t trigPin, uint8_t echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // bu timeout u kodun donmasını engelliyor.
  // echoya geri dönen bişi olmazsa burada bekleme atlayıp devam et demeye getiriyor (zaman aşımı mantıgı)
  long distance = (duration / 2) / 29.1;
  
  // Eğer mesafe 0 gelmişse (timeout), engeli sonsuzda kabul et (örneğin 400 cm)
  if (distance == 0) return 400; 
  
  return distance;
}

 
void loop() {

/*
Geçen Konuştugumuz konu
Kod buranın altında mySerial da .available() komutuyla (Bluetooth pinimize bakıyor) ve mesela F i görüyor..
Buradan okuyor ve aracı ileri kuruyor.
Loop sebebiyle tekrar başa dönüyor ve .available() bu sefer BOŞ görüyor ve bu if'e hiç girmiyor
yani dataya yeni atama yapılmıyor
data degişkeni ise global kapsamda oldugu için (satır 3'te tanımlanmış),
önceki degerini koruyor
yani bu if in altında data tkrr F ile çalışmaya devam ediyor.
*/

if(mySerial.available()){
  data = mySerial.read();
  Serial.println(data);
}
 
if (data == 'F') { 
  long front_cm  = mesafeOku(on_trig, on_echo);

  if (front_cm < 8) dur(); 
  else ileri();
}

else if(data == 'B'){      
  long back_cm = mesafeOku(arka_trig, arka_echo);

  if(back_cm < 8) dur();
  else ileri();
}
 
else if(data == 'L'){      
  long left_cm = mesafeOku(sol_trig, sol_echo);
  long front_cm = mesafeOku(on_trig, on_echo);

  if(left_cm < 8 || front_cm < 8) dur();
  else sol();
}
 
else if(data == 'R'){   
  long right_cm = mesafeOku(sag_trig, sag_echo);
  long front_cm = mesafeOku(front_trig, front_echo);

  if(right_cm <8 || front_cm <8) dur();
  else sag();
}
 
else if(data == 'S'){     
  dur();
}

}