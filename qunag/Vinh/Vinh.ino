// #include <Servo.h>

// Servo myservo;

// void setup() {
//   Serial.begin(9600);
//   myservo.attach(9);
//   myservo.write(0);

//   pinMode(13, OUTPUT);     
//   pinMode(2, OUTPUT);      
//   pinMode(3, OUTPUT);      
//   pinMode(5, OUTPUT);      
//   pinMode(4, INPUT_PULLUP); // Button (NHẢ = HIGH, NHẤN = LOW)

//   Serial.println("Ready. Please scan your RFID TAG...");
// }

// void loop() {
//   int buttonState = digitalRead(4);

//   // ============================================================
//   //  TRẠNG THÁI VÀO — BUTTON KHÔNG NHẤN (HIGH)
//   // ============================================================
//   if (buttonState == HIGH) {
//     digitalWrite(5, LOW);   // LED D5 tắt (mặc định)

//     // Có dữ liệu thẻ RFID gửi từ Serial?
//     if (Serial.available()) {
//       String id = Serial.readStringUntil('\n');
//       id.trim();

//       Serial.print("TAG: ");
//       Serial.println(id);

//       // ---------- Kiểm tra độ dài ----------
//       if (id.length() < 6) {
//         Serial.println("Invalid length!");

//         // báo lỗi 3 lần
//         for (int i = 0; i < 3; i++) {
//           digitalWrite(2, HIGH);
//           digitalWrite(3, HIGH);
//           delay(200);
//           digitalWrite(2, LOW);
//           digitalWrite(3, LOW);
//           delay(200);
//         }
//         myservo.write(0);
//         return;
//       }

//       // ---------- Kiểm tra đúng thẻ ----------
//       if (id == "AB123456789A" ||
//           id == "123456" ||
//           id == "HELLO1")
//       {
//         Serial.println("Valid TAG");

//         // Báo 1 lần
//         digitalWrite(2, HIGH);
//         digitalWrite(3, HIGH);
//         delay(200);
//         digitalWrite(2, LOW);
//         digitalWrite(3, LOW);

//         // Servo mở 3 giây
//         myservo.write(180);
//         delay(3000);
//         myservo.write(0);
//       }
//       else {
//         Serial.println("Invalid TAG");

//         // Báo 3 lần
//         for (int i = 0; i < 3; i++) {
//           digitalWrite(2, HIGH);
//           digitalWrite(3, HIGH);
//           delay(200);
//           digitalWrite(2, LOW);
//           digitalWrite(3, LOW);
//           delay(200);
//         }

//         myservo.write(0);
//       }
//     }
//   }

//   // ============================================================
//   //  TRẠNG THÁI RA — BUTTON NHẤN (LOW)
//   // ============================================================
// else {
//     digitalWrite(5, HIGH);  // LED D5 sáng báo trạng thái RA

//     Serial.println("OUT - Please scan RFID TAG...");

//     // Chờ RFID quét vào
//     while (!Serial.available()) {
//       // đợi đến khi nhận được thẻ
//     }

//     String id = Serial.readStringUntil('\n');
//     id.trim();

//     Serial.print("OUT - TAG: ");
//     Serial.println(id);

//     // Chỉ in thẻ, KHÔNG kiểm tra đúng sai
//     // Sau đó mở cửa

//     myservo.write(180);
//     delay(2000);
//     myservo.write(0);
//   }
// }


// #include <Servo.h>

// Servo myservo;

// void setup() {
//   Serial.begin(9600);
//   myservo.attach(9);
//   myservo.write(0);

//   pinMode(13, OUTPUT);     
//   pinMode(3, OUTPUT);      
//   pinMode(3, OUTPUT);      
//   pinMode(5, OUTPUT);      
//   pinMode(4, INPUT_PULLUP); // Button (NHẢ = HIGH, NHẤN = LOW)

//   Serial.println("Ready. Please scan your RFID TAG...");
// }

// void loop() {
//   int buttonState = digitalRead(4);

//   // ============================================================
//   //  TRẠNG THÁI VÀO — BUTTON KHÔNG NHẤN (HIGH)
//   // ============================================================
//   if (buttonState == HIGH) {
//     digitalWrite(5, LOW);   // LED D5 tắt (mặc định)

//     // Có dữ liệu thẻ RFID gửi từ Serial?
//     if (Serial.available()) {
//       String id = Serial.readStringUntil('\n');
//       id.trim();

//       Serial.print("TAG: ");
//       Serial.println(id);

//       // ---------- Kiểm tra độ dài ----------
//       if (id.length() < 6) {
//         Serial.println("Invalid length!");

//         // báo lỗi 3 lần
//         for (int i = 0; i < 3; i++) {
//           digitalWrite(2, HIGH);
//           digitalWrite(3, HIGH);
//           delay(200);
//           digitalWrite(2, LOW);
//           digitalWrite(3, LOW);
//           delay(200);
//         }
//         myservo.write(0);
//         return;
//       }

//       // ---------- Kiểm tra đúng thẻ ----------
//       if (id == "AB123456789A" ||
//           id == "123456" ||
//           id == "HELLO1")
//       {
//         Serial.println("Valid TAG");

//         // Báo 1 lần
//         digitalWrite(2, HIGH);
//         digitalWrite(3, HIGH);
//         delay(200);
//         digitalWrite(2, LOW);
//         digitalWrite(3, LOW);

//         // Servo mở 3 giây
//         myservo.write(180);
//         delay(3000);
//         myservo.write(0);
//       }
//       else {
//         Serial.println("Invalid TAG");

//         // Báo 3 lần
//         for (int i = 0; i < 3; i++) {
//           digitalWrite(2, HIGH);
//           digitalWrite(3, HIGH);
//           delay(200);
//           digitalWrite(2, LOW);
//           digitalWrite(3, LOW);
//           delay(200);
//         }

//         myservo.write(0);
//       }
//     }
//   }

//   // ============================================================
//   //  TRẠNG THÁI RA — BUTTON NHẤN (LOW)
//   // ============================================================
// else {
//     digitalWrite(5, HIGH);  // LED D5 sáng báo trạng thái RA

//     Serial.println("OUT - Please scan RFID TAG...");

//     // Chờ RFID quét vào
//     while (!Serial.available()) {
//       // đợi đến khi nhận được thẻ
//     }

//     String id = Serial.readStringUntil('\n');
//     id.trim();

//     Serial.print("OUT - TAG: ");
//     Serial.println(id);

//     // Chỉ in thẻ, KHÔNG kiểm tra đúng sai
//     // Sau đó mở cửa

//     myservo.write(180);
//     delay(2000);
//     myservo.write(0);
//   }
// }























// code chuẩn

// #include <Servo.h>

// Servo myservo;

// void setup() {
//   Serial.begin(9600);

//   myservo.attach(13);      // Servo điều khiển cổng ở chân 13
//   myservo.write(0);

//   pinMode(5, OUTPUT);      // LED trạng thái
//   pinMode(12, OUTPUT);     // Loa
//   pinMode(6, INPUT_PULLUP); // Button (LOW = vào, HIGH = ra)

//   Serial.println("System Ready...");
// }

// void beep(int times) {
//   for (int i = 0; i < times; i++) {
//     digitalWrite(12, HIGH);
//     delay(200);
//     digitalWrite(12, LOW);
//     delay(200);
//   }
// }

// void loop() {
//   int buttonState = digitalRead(6);

//   // ============================================================
//   //  TRẠNG THÁI VÀO — BUTTON LOW
//   // ============================================================
//   if (buttonState == HIGH) {

//     digitalWrite(5, LOW);   // LED tắt = trạng thái VÀO

//     if (Serial.available()) {

//       String id = Serial.readStringUntil('\n');
//       id.trim();

//       Serial.print("IN - TAG: ");
//       Serial.println(id);

//       // ---- Kiểm tra đúng thẻ ----
//       if (id == "AB123456789A" ||
//           id == "123456" ||
//           id == "HELLO1") 
//       {
//         Serial.println("VALID TAG");

//         beep(1);          // kêu 1 lần
//         myservo.write(180);   // mở cửa
//         delay(2500);
//         myservo.write(0);
//       }
//       else {
//         Serial.println("INVALID TAG");

//         beep(3);          // kêu 3 lần
//         myservo.write(0); // không mở
//       }
//     }
//   }

//   // ============================================================
//   //  TRẠNG THÁI RA — BUTTON HIGH
//   // ============================================================
//   else {

//     digitalWrite(5, HIGH); // LED sáng = trạng thái RA

//     Serial.println("OUT MODE - Scan RFID...");

//     // Chờ có thẻ gửi vào
//     while (!Serial.avai123456lable()) {
//       // đợi
//     }

//     String id = Serial.readStringUntil('\n');
//     id.trim();

//     Serial.print("OUT - TAG: ");
//     Serial.println(id);

//     // Không kiểm tra đúng sai — chỉ mở cửa
//     myservo.write(180);
//     delay(2000);
//     myservo.write(0);
//   }
// }


///==================================================

#include <Servo.h>

Servo myservo;

bool modeIN = true;   // true = VÀO, false = RA
bool lastButton = HIGH;

void setup() {
  Serial.begin(9600);

  myservo.attach(13);
  myservo.write(0);

  pinMode(5, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(6, INPUT_PULLUP); // Button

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
  bool button = digitalRead(6);

  // ============================================================
  //  NHẤN NÚT → ĐỔI CHẾ ĐỘ (Toggle)
  // ============================================================
  if (button == LOW && lastButton == HIGH) {
    modeIN = !modeIN;   // Đổi chế độ
    Serial.print("MODE CHANGED → ");
    Serial.println(modeIN ? "IN" : "OUT");
    delay(200); // chống dội nút
  }
  lastButton = button;

  // ============================================================
  //  CHẾ ĐỘ VÀO
  // ============================================================
  if (modeIN) {
    digitalWrite(5, LOW);  // LED tắt = IN mode

    if (Serial.available()) {
      String id = Serial.readStringUntil('\n');
      id.trim();

      Serial.print("IN - TAG: ");
      Serial.println(id);

      if (id == "AB123456789A" || id == "123456" || id == "HELLO1") {
        Serial.println("VALID TAG");
        beep(1);
        myservo.write(180);
        delay(2000);
        myservo.write(0);
      } else {
        Serial.println("INVALID TAG");
        beep(3);
      }
    }
  }

  // ============================================================
  //  CHẾ ĐỘ RA
  // ============================================================
  else {
    digitalWrite(5, HIGH);  // LED sáng = OUT mode
    Serial.println("OUT MODE - Scan RFID...");

    if (Serial.available()) {
      String id = Serial.readStringUntil('\n');
      id.trim();

      Serial.print("OUT - TAG: ");
      Serial.println(id);

      myservo.write(180);
      delay(2000);
      myservo.write(0);
    }
  }
}


// #include <Servo.h>

// Servo myservo;

// bool modeIN = true;            
// bool lastButton = HIGH;

// bool servoEnabled = false;     // ⬅️ MẶC ĐỊNH TẮT
// bool lastServoBtn = HIGH;      

// void setup() {
//   Serial.begin(9600);

//   myservo.attach(13);
//   myservo.write(0);

//   pinMode(5, OUTPUT);
//   pinMode(12, OUTPUT);

//   pinMode(6, INPUT_PULLUP);
//   pinMode(4, INPUT_PULLUP);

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
//   bool button = digitalRead(6);
//   bool servoBtn = digitalRead(4);

//   // ------------------------------------------------------------
//   // Đổi MODE IN/OUT
//   // ------------------------------------------------------------
//   if (button == LOW && lastButton == HIGH) {
//     modeIN = !modeIN;
//     Serial.print("MODE CHANGED → ");
//     Serial.println(modeIN ? "IN" : "OUT");
//     delay(200);
//   }
//   lastButton = button;

//   // ------------------------------------------------------------
//   // Bấm nút D4 → BẬT/TẮT SERVO
//   // ------------------------------------------------------------

// if (servoBtn == LOW && lastServoBtn == HIGH) {
  
//   servoEnabled = !servoEnabled;   // TOGGLE

//   Serial.print("SERVO STATE → ");
//   Serial.println(servoEnabled ? "ON" : "OFF");

//   if (servoEnabled) {
//     myservo.write(180);    // ⬅️ BẬT → servo quay 90°
//   } else {
//     myservo.write(0);     // ⬅️ TẮT → servo về 0°
//   }

//   delay(200);
// }

// lastServoBtn = servoBtn;


//   // ------------------------------------------------------------
//   // CHẾ ĐỘ VÀO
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

//   // ------------------------------------------------------------
//   // CHẾ ĐỘ RA
//   // ------------------------------------------------------------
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



