#include <ESP32Servo.h>

#define RAIN_SENSOR 34
#define SERVO_PIN 18

Servo servo;

bool jemuranMasuk = false;

void setup() {
  Serial.begin(115200);

  servo.attach(SERVO_PIN);

  servo.write(0); // keluar
}

void loop() {

  int nilai = analogRead(RAIN_SENSOR);

  Serial.println(nilai);

  // Sesuaikan setelah lihat nilai sensormu
  if(nilai < 2000 && !jemuranMasuk) {

    servo.write(90);

    jemuranMasuk = true;

    Serial.println("HUJAN -> JEMURAN MASUK");
  }

  // Baru keluar lagi kalau benar-benar kering
  if(nilai > 3000 && jemuranMasuk) {

    servo.write(0);

    jemuranMasuk = false;

    Serial.println("CERAH -> JEMURAN KELUAR");
  }

  delay(500);
}
