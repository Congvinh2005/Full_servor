#include <Servo.h>

Servo myservo;

// ==============================
// Trạng thái hệ thống
// ==============================
bool modeIN = true;          // true = IN, false = OUT
bool lastButton = HIGH;

bool servoEnabled = false;   // mặc định tắt
bool lastServoBtn = HIGH;

void setup() {
  Serial.begin(9600);

  myservo.attach(13);
  myservo.write(0);

  pinMode(5, OUTPUT);     // LED báo mode
  pinMode(12, OUTPUT);    // Buzzer
  pinMode(6, INPUT_PULLUP); // nút đổi MODE IN/OUT
  pinMode(4, INPUT_PULLUP); // nút bật/tắt servo

  Serial.println("System Ready...");
}

void beep(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(12, HIGH);
    delay(150);
    digitalWrite(12, LOW);
    delay(150);
  }
}

void loop() {

  bool button = digitalRead(6);     // nút đổi chế độ
  bool servoBtn = digitalRead(4);   // nút bật/tắt servo

  // ============================================================
  // 1) NHẤN NÚT D6 → ĐỔI MODE IN/OUT
  // ============================================================
  if (button == LOW && lastButton == HIGH) {
    modeIN = !modeIN;
    Serial.print("MODE CHANGED → ");
    Serial.println(modeIN ? "IN" : "OUT");
    delay(200);
  }
  lastButton = button;


  // ============================================================
  // 2) NHẤN NÚT D4 → TOGGLE BẬT/TẮT SERVO
  // ============================================================
  if (servoBtn == LOW && lastServoBtn == HIGH) {
    servoEnabled = !servoEnabled;

    Serial.print("SERVO STATE → ");
    Serial.println(servoEnabled ? "ON" : "OFF");

    if (servoEnabled) {
      myservo.write(90);   // BẬT → servo quay 90° (báo hiệu)
    } else {
      myservo.write(0);    // TẮT → về 0°
    }

    delay(200);
  }
  lastServoBtn = servoBtn;


  // ============================================================
  // 3) CHẾ ĐỘ IN
  // ============================================================
  if (modeIN) {
    digitalWrite(5, LOW);

    if (Serial.available()) {
      String id = Serial.readStringUntil('\n');
      id.trim();

      Serial.print("IN - TAG: ");
      Serial.println(id);

      if (id == "AB123456789A" || id == "123456" || id == "HELLO1") {

        Serial.println("VALID TAG");
        beep(1);

        if (servoEnabled) {
          myservo.write(180);
          delay(2000);
          myservo.write(0);
        } else {
          Serial.println("⚠ Servo TẮT → Không mở cổng");
        }

      } else {
        Serial.println("INVALID TAG");
        beep(3);
      }
    }
  }


  // ============================================================
  // 4) CHẾ ĐỘ OUT
  // ============================================================
  else {
    digitalWrite(5, HIGH);
    Serial.println("OUT MODE - Scan RFID...");

    if (Serial.available()) {
      String id = Serial.readStringUntil('\n');
      id.trim();

      Serial.print("OUT - TAG: ");
      Serial.println(id);

      if (servoEnabled) {
        myservo.write(180);
        delay(2000);
        myservo.write(0);
      } else {
        Serial.println("⚠ Servo TẮT → Không mở cổng");
      }
    }
  }
}
