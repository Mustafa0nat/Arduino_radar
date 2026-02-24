#include <Servo.h>

Servo sg90;
int trigger = 12;
int echo = 13;
long sure;
int uzaklik;

void setup() {
  pinMode(trigger, OUTPUT);
  pinMode(echo, INPUT);
  Serial.begin(9600);
  sg90.attach(5);
}

void loop() {
  // 15 dereceden 165 dereceye gidiş
  for (int i = 15; i <= 165; i++) {
    sg90.write(i);
    delay(30); // Servo'nun konum alması için kısa bir süre
    uzaklik = uzaklik_hesapla();
    
    // Processing'in beklediği format: açı,uzaklik.
    Serial.print(i);
    Serial.print(",");
    Serial.print(uzaklik);
    Serial.print("."); 
  }
  
  // 165 dereceden 15 dereceye dönüş
  for (int i = 165; i > 15; i--) {
    sg90.write(i);
    delay(30);
    uzaklik = uzaklik_hesapla();
    
    Serial.print(i);
    Serial.print(",");
    Serial.print(uzaklik);
    Serial.print(".");
  }
}

int uzaklik_hesapla() {
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);
  
  sure = pulseIn(echo, HIGH, 30000); // 30ms timeout ekledik
  uzaklik = sure * 0.034 / 2;
  
  // HATA KONTROLÜ: 
  // Mesafe 0 ise veya 40 cm'den büyükse, radarın kırmızı 
  // olmaması için bu veriyi "menzil dışı" kabul edelim.
  if (uzaklik <= 0 || uzaklik > 40) {
    return 40; // Ekranın temiz (yeşil) kalması için max mesafe döndür
  }
  return uzaklik;
}