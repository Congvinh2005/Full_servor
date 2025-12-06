// #include <Servo.h>

// Servo myservo;

// // ==============================
// // Trạng thái hệ thống
// // ==============================
// bool modeIN = true;          // true = IN, false = OUT
// bool lastButton = HIGH;

// bool servoEnabled = false;   // mặc định tắt
// bool lastServoBtn = HIGH;

// void setup() {
//   Serial.begin(9600);

//   myservo.attach(13);
//   myservo.write(0);

//   pinMode(5, OUTPUT);     // LED báo mode
//   pinMode(12, OUTPUT);    // Buzzer
//   pinMode(6, INPUT_PULLUP); // nút đổi MODE IN/OUT
//   pinMode(4, INPUT_PULLUP); // nút bật/tắt servo

//   Serial.println("System Ready...");
// }

// void beep(int times) {
//   for (int i = 0; i < times; i++) {
//     digitalWrite(12, HIGH);
//     delay(150);
//     digitalWrite(12, LOW);
//     delay(150);
//   }
// }

// void loop() {

//   bool button = digitalRead(6);     // nút đổi chế độ
//   bool servoBtn = digitalRead(4);   // nút bật/tắt servo

//   // ============================================================
//   // 1) NHẤN NÚT D6 → ĐỔI MODE IN/OUT
//   // ============================================================
//   if (button == LOW && lastButton == HIGH) {
//     modeIN = !modeIN;
//     Serial.print("MODE CHANGED → ");
//     Serial.println(modeIN ? "IN" : "OUT");
//     delay(200);
//   }
//   lastButton = button;


//   // ============================================================
//   // 2) NHẤN NÚT D4 → TOGGLE BẬT/TẮT SERVO
//   // ============================================================
//   if (servoBtn == LOW && lastServoBtn == HIGH) {
//     servoEnabled = !servoEnabled;

//     Serial.print("SERVO STATE → ");
//     Serial.println(servoEnabled ? "ON" : "OFF");

//     if (servoEnabled) {
//       myservo.write(90);   // BẬT → servo quay 90° (báo hiệu)
//     } else {
//       myservo.write(0);    // TẮT → về 0°
//     }

//     delay(200);
//   }
//   lastServoBtn = servoBtn;


//   // ============================================================
//   // 3) CHẾ ĐỘ IN
//   // ============================================================
//   if (modeIN) {
//     digitalWrite(5, LOW);

//     if (Serial.available()) {
//       String id = Serial.readStringUntil('\n');
//       id.trim();

//       Serial.print("IN - TAG: ");
//       Serial.println(id);

//       if (id == "AB123456789A" || id == "123456" || id == "HELLO1") {

//         Serial.println("VALID TAG");
//         beep(1);

//         if (servoEnabled) {
//           myservo.write(180);
//           delay(2000);
//           myservo.write(0);
//         } else {
//           Serial.println("⚠ Servo TẮT → Không mở cổng");
//         }

//       } else {
//         Serial.println("INVALID TAG");
//         beep(3);
//       }
//     }
//   }


//   // ============================================================
//   // 4) CHẾ ĐỘ OUT
//   // ============================================================
//   else {
//     digitalWrite(5, HIGH);
//     Serial.println("OUT MODE - Scan RFID...");

//     if (Serial.available()) {
//       String id = Serial.readStringUntil('\n');
//       id.trim();

//       Serial.print("OUT - TAG: ");
//       Serial.println(id);

//       if (servoEnabled) {
//         myservo.write(180);
//         delay(2000);
//         myservo.write(0);
//       } else {
//         Serial.println("⚠ Servo TẮT → Không mở cổng");
//       }
//     }
//   }
// }


// #include <Servo.h>

// Servo myservo;

// // ==============================
// // Trạng thái hệ thống
// // ==============================
// bool modeIN = true;          // true = IN, false = OUT
// bool servoEnabled = false;

// // ==============================
// // Chống dội nút
// // ==============================
// unsigned long lastDebounceMode = 0;
// unsigned long lastDebounceServo = 0;
// const int debounceDelay = 60;

// bool lastModeState = HIGH;
// bool lastServoState = HIGH;

// void setup() {
//   Serial.begin(9600);

//   myservo.attach(13);
//   myservo.write(0);

//   pinMode(5, OUTPUT);
//   pinMode(12, OUTPUT);
//   pinMode(6, INPUT_PULLUP); // nút MODE
//   pinMode(4, INPUT_PULLUP); // nút Servo

//   Serial.println("System Ready...");
// }

// void beep(int times) {
//   for (int i = 0; i < times; i++) {
//     digitalWrite(12, HIGH);
//     delay(150);
//     digitalWrite(12, LOW);
//     delay(150);
//   }
// }

// void loop() {

//   // ============================
//   // 1) Đọc nút MODE (D6)
//   // ============================
//   bool readingMode = digitalRead(6);
//   if (readingMode != lastModeState) {
//     lastDebounceMode = millis();
//   }

//   if ((millis() - lastDebounceMode) > debounceDelay) {
//     if (readingMode == LOW && lastModeState == HIGH) {
//       modeIN = !modeIN;
//       Serial.print("MODE CHANGED → ");
//       Serial.println(modeIN ? "IN" : "OUT");
//     }
//   }
//   lastModeState = readingMode;

//   // ============================
//   // 2) Đọc nút Servo (D4)
//   // ============================
//   bool readingServo = digitalRead(4);
//   if (readingServo != lastServoState) {
//     lastDebounceServo = millis();
//   }

//   if ((millis() - lastDebounceServo) > debounceDelay) {
//     if (readingServo == LOW && lastServoState == HIGH) {
//       servoEnabled = !servoEnabled;
//       Serial.print("SERVO STATE → ");
//       Serial.println(servoEnabled ? "ON" : "OFF");

//       myservo.write(servoEnabled ? 90 : 0);
//     }
//   }
//   lastServoState = readingServo;

//   // ============================
//   // 3) MODE IN
//   // ============================
//   if (modeIN) {
//     digitalWrite(5, LOW);

//     if (Serial.available()) {
//       String id = Serial.readStringUntil('\n');
//       id.trim();

//       Serial.print("IN - TAG: ");
//       Serial.println(id);

//       if (id == "AB123456789A" || id == "123456" || id == "HELLO1") {

//         Serial.println("VALID TAG");
//         beep(1);

//         if (servoEnabled) {
//           myservo.write(180);
//           delay(2000);
//           myservo.write(0);
//         } else {
//           Serial.println("Servo OFF → Không mở cổng");
//         }

//       } else {
//         Serial.println("INVALID TAG");
//         beep(3);
//       }
//     }
//   }

//   // ============================
//   // 4) MODE OUT
//   // ============================
//   else {
//     digitalWrite(5, HIGH);
//     if (Serial.available()) {
//       String id = Serial.readStringUntil('\n');
//       id.trim();

//       Serial.print("OUT - TAG: ");
//       Serial.println(id);

//       if (servoEnabled) {
//         myservo.write(180);
//         delay(2000);
//         myservo.write(0);
//       } else {
//         Serial.println("Servo OFF → Không mở cổng");
//       }
//     }
//   }
// }



// #include <Servo.h>

// Servo myservo;

// // --- MODE IN/OUT ---
// bool modeIN = true;
// bool lastButton = HIGH;

// // --- SERVO THỦ CÔNG (D4) ---
// bool manualServoState = false;    // Bật/tắt servo bằng tay
// bool lastManualBtn = HIGH;

// void setup() {
//   Serial.begin(9600);

//   myservo.attach(13);
//   myservo.write(0);

//   pinMode(5, OUTPUT);
//   pinMode(12, OUTPUT);

//   pinMode(6, INPUT_PULLUP);  // Nút đổi IN/OUT
//   pinMode(4, INPUT_PULLUP);  // Nút bật/tắt servo thủ công

//   Serial.println("System Ready...");
// }

// void beep(int times) {
//   for (int i = 0; i < times; i++) {
//     digitalWrite(12, HIGH);
//     delay(150);
//     digitalWrite(12, LOW);
//     delay(150);
//   }
// }

// // =============================================================
// // HÀM MỞ CỔNG (180° → 0°) — KHÔNG ẢNH HƯỞNG SERVO THỦ CÔNG
// // =============================================================
// void openGate() {
//   Serial.println("Door open");
//   myservo.write(180);
//   delay(2000);
//   myservo.write(0);

//   // Nếu servo thủ công đang bật → trả về 90° đúng trạng thái
//   if (manualServoState) {
//     myservo.write(90);
//   }
// }

// void loop() {
//   bool modeBtn = digitalRead(6);
//   bool manualBtn = digitalRead(4);

//   // ------------------------------------------------------------
//   // 1) ĐỔI MODE IN/OUT
//   // ------------------------------------------------------------
//   if (modeBtn == LOW && lastButton == HIGH) {
//     modeIN = !modeIN;
//     Serial.print("MODE CHANGED → ");
//     Serial.println(modeIN ? "IN" : "OUT");
//     delay(200);
//   }
//   lastButton = modeBtn;

//   // ------------------------------------------------------------
//   // 2) BẬT/TẮT SERVO THỦ CÔNG (D4)
//   // ------------------------------------------------------------
//   if (manualBtn == LOW && lastManualBtn == HIGH) {
//     manualServoState = !manualServoState;

//     Serial.print("MANUAL SERVO → ");
//     Serial.println(manualServoState ? "ON" : "OFF");

//     if (manualServoState) myservo.write(180);
//     else myservo.write(0);

//     delay(200);
//   }
//   lastManualBtn = manualBtn;

//   // ------------------------------------------------------------
//   // 3) CHẾ ĐỘ IN
//   // ------------------------------------------------------------
//   if (modeIN) {
//     digitalWrite(5, LOW);

//     if (Serial.available()) {
//       String id = Serial.readStringUntil('\n');
//       id.trim();

//       Serial.print("IN - TAG: ");
//       Serial.println(id);

//       if (id == "AB123456789A" || id == "123456" || id == "HELLO1") {
//         Serial.println("VALID TAG");
//         beep(1);
//         openGate();
//       } else {
//         Serial.println("INVALID TAG");
//         beep(3);
//       }
//     }
//   }

//   // ------------------------------------------------------------
//   // 4) CHẾ ĐỘ OUT
//   // ------------------------------------------------------------
//   else {
//     digitalWrite(5, HIGH);
//     Serial.println("OUT MODE - Scan RFID...");

//     if (Serial.available()) {
//       String id = Serial.readStringUntil('\n');
//       id.trim();

//       Serial.print("OUT - TAG: ");
//       Serial.println(id);

//       openGate();
//     }
//   }
// }





// #include <Servo.h>

// Servo myservo;

// // --- MODE IN/OUT ---
// bool modeIN = true;
// bool lastButton = HIGH;

// // --- SERVO THỦ CÔNG (D4) ---
// bool manualServoState = false;
// bool lastManualBtn = HIGH;

// bool printedOutMsg = false;   // Ngăn OUT MODE spam log

// void setup() {
//   Serial.begin(9600);

//   myservo.attach(13);
//   myservo.write(0);

//   pinMode(5, OUTPUT);
//   pinMode(12, OUTPUT);

//   pinMode(6, INPUT_PULLUP);  // Nút đổi IN/OUT
//   pinMode(4, INPUT_PULLUP);  // Nút bật/tắt servo thủ công

//   Serial.println("System Ready...");
// }

// void beep(int times) {
//   for (int i = 0; i < times; i++) {
//     digitalWrite(12, HIGH);
//     delay(150);
//     digitalWrite(12, LOW);
//     delay(150);
//   }
// }

// // =============================================================
// // HÀM MỞ CỔNG (180° → 0°) — KHÔNG ẢNH HƯỞNG SERVO THỦ CÔNG
// // =============================================================
// void openGate() {
//   Serial.println("Gate Opening...");
//   myservo.write(180);
//   delay(2000);
//   myservo.write(0);

//   // Trả lại đúng trạng thái servo thủ công
//   if (manualServoState) {
//     myservo.write(180);   // hoặc 90 nếu bạn muốn
//   }
// }

// void loop() {
//   bool modeBtn = digitalRead(6);
//   bool manualBtn = digitalRead(4);

//   // ------------------------------------------------------------
//   // 1) ĐỔI MODE IN/OUT
//   // ------------------------------------------------------------
//   if (modeBtn == LOW && lastButton == HIGH) {
//     modeIN = !modeIN;

//     Serial.print("MODE CHANGED : ");
//     Serial.println(modeIN ? "IN" : "OUT");

//     printedOutMsg = false;  // Reset để OUT không spam nữa

//     delay(200);
//   }
//   lastButton = modeBtn;

//   // ------------------------------------------------------------
//   // 2) BẬT/TẮT SERVO THỦ CÔNG (D4)
//   // ------------------------------------------------------------
//   if (manualBtn == LOW && lastManualBtn == HIGH) {
//     manualServoState = !manualServoState;

//     Serial.print("MANUAL SERVO : ");
//     Serial.println(manualServoState ? "ON" : "OFF");

//     if (manualServoState) myservo.write(180);
//     else myservo.write(0);

//     delay(200);
//   }
//   lastManualBtn = manualBtn;

//   // ------------------------------------------------------------
//   // 3) CHẾ ĐỘ IN
//   // ------------------------------------------------------------
//   if (modeIN) {
//     digitalWrite(5, LOW);

//     if (Serial.available()) {
//       String id = Serial.readStringUntil('\n');
//       id.trim();

//       Serial.print("IN - TAG: ");
//       Serial.println(id);

//       if (id == "AB123456789A" || id == "123456" || id == "HELLO1") {
//         Serial.println("VALID TAG");
//         beep(1);
//         openGate();
//       } else {
//         Serial.println("INVALID TAG");
//         beep(3);
//       }
//     }
//   }

//   // ------------------------------------------------------------
//   // 4) CHẾ ĐỘ OUT (KHÔNG SPAM LOG)
//   // ------------------------------------------------------------
//   else {
//     digitalWrite(5, HIGH);

//     if (!printedOutMsg) {
//       Serial.println("OUT MODE - Waiting for RFID...");
//       printedOutMsg = true;
//     }

//     if (Serial.available()) {
//       String id = Serial.readStringUntil('\n');
//       id.trim();

//       Serial.print("OUT - TAG: ");
//       Serial.println(id);

//       openGate();
//     }
//   }
// }




#include <Servo.h>

Servo myservo;

// --- MODE IN/OUT ---
bool modeIN = true;
bool lastButton = HIGH;

// --- SERVO THỦ CÔNG (D4) ---
bool manualServoState = false;
bool lastManualBtn = HIGH;

// --- TRẠNG THÁI LOG ---
bool printedInMsg = false;
bool printedOutMsg = false;

void setup() {
  Serial.begin(9600);

  myservo.attach(13);
  myservo.write(0);

  pinMode(5, OUTPUT);
  pinMode(12, OUTPUT);

  pinMode(6, INPUT_PULLUP);  // Nút đổi IN/OUT
  pinMode(4, INPUT_PULLUP);  // Nút bật/tắt servo thủ công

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

// =============================================================
// HÀM MỞ CỔNG (180° → 0°) — KHÔNG ẢNH HƯỞNG SERVO THỦ CÔNG
// =============================================================
void openGate() {
  Serial.println("Gate Opening...");
  myservo.write(180);
  delay(2000);
  myservo.write(0);

  // Nếu servo thủ công đang ON → trả lại đúng góc
  if (manualServoState) {
    myservo.write(180);   // hoặc 90 nếu bạn muốn
  }
}

void loop() {
  bool modeBtn = digitalRead(6);
  bool manualBtn = digitalRead(4);

  // ------------------------------------------------------------
  // 1) ĐỔI MODE IN/OUT
  // ------------------------------------------------------------
  if (modeBtn == LOW && lastButton == HIGH) {
    modeIN = !modeIN;

    Serial.print("MODE CHANGED : ");
    Serial.println(modeIN ? "IN" : "OUT");

    // Reset log để không spam
    printedInMsg = false;
    printedOutMsg = false;

    delay(200);
  }
  lastButton = modeBtn;

  // ------------------------------------------------------------
  // 2) BẬT/TẮT SERVO THỦ CÔNG (D4)
  // ------------------------------------------------------------
  if (manualBtn == LOW && lastManualBtn == HIGH) {
    manualServoState = !manualServoState;

    Serial.print("MANUAL SERVO : ");
    Serial.println(manualServoState ? "ON" : "OFF");

    if (manualServoState) myservo.write(180);
    else myservo.write(0);

    delay(200);
  }
  lastManualBtn = manualBtn;

  // ------------------------------------------------------------
  // 3) CHẾ ĐỘ IN — IN LOG 1 LẦN
  // ------------------------------------------------------------
  if (modeIN) {
    digitalWrite(5, LOW);

    if (!printedInMsg) {
      Serial.println("IN MODE - Waiting for RFID...");
      printedInMsg = true;
    }

    if (Serial.available()) {
      String id = Serial.readStringUntil('\n');
      id.trim();

      Serial.print("IN - TAG: ");
      Serial.println(id);

      if (id == "AB123456789A" || id == "123456" || id == "HELLO1") {
        Serial.println("VALID TAG");
        beep(1);
        openGate();
      } else {
        Serial.println("INVALID TAG");
        beep(3);
      }
    }
  }

  // ------------------------------------------------------------
  // 4) CHẾ ĐỘ OUT — IN LOG 1 LẦN KHÔNG SPAM
  // ------------------------------------------------------------
  else {
    digitalWrite(5, HIGH);

    if (!printedOutMsg) {
      Serial.println("OUT MODE - Waiting for RFID...");
      printedOutMsg = true;
    }

    if (Serial.available()) {
      String id = Serial.readStringUntil('\n');
      id.trim();

      Serial.print("OUT - TAG: ");
      Serial.println(id);

      openGate();
    }
  }
}

