


#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== CHÂN KẾT NỐI =====
const int pirPin = 8;
const int speakerPin = 9;
const int alarmLed = 5;
const int alarmButton = 7;

const int LED_PIN = 11;   // LED điều khiển Bluetooth
const int BTN_LED = 10;   // Nút cho LED điều khiển

// ===== TRẠNG THÁI =====
bool systemOn = false;     
bool detected = false;
bool ledState = false;

bool lastAlarmBtn = HIGH;
bool lastBtnLed = HIGH;

unsigned long lastButtonTime = 0;
const unsigned long debounceDelay = 150;

String cmd = "";

void setup() {
  Serial.begin(9600);

  pinMode(pirPin, INPUT);
  pinMode(speakerPin, OUTPUT);
  pinMode(alarmLed, OUTPUT);
  pinMode(alarmButton, INPUT_PULLUP);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BTN_LED, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();

  // ===== DÒNG 1: TÊN NHÓM =====
  lcd.setCursor(0, 0);
  lcd.print("Smart Home Group 3");
}

void loop() {

  // ==========================
  // 1️⃣ ĐỌC LỆNH BLUETOOTH
  // ==========================
  while (Serial.available()) {
    delay(5);
    cmd += char(Serial.read());
  }

  if (cmd.length() > 0) {
    cmd.trim();

    // --- Điều khiển LED ---
    if (cmd.indexOf("bật led") >= 0 || cmd.indexOf("led on") >= 0) {
      ledState = true;
    }
    else if (cmd.indexOf("tắt led") >= 0 || cmd.indexOf("led off") >= 0) {
      ledState = false;
    }

    // --- Điều khiển hệ thống ALARM ---
    else if (cmd.indexOf("bật cảnh báo") >= 0 || cmd.indexOf("alarm on") >= 0) {
      systemOn = true;
    }
    else if (cmd.indexOf("tắt cảnh báo") >= 0 || cmd.indexOf("alarm off") >= 0) {
      systemOn = false;
      noTone(speakerPin);
      digitalWrite(alarmLed, LOW);
    }

    cmd = "";
  }

  // ==========================
  // 2️⃣ NÚT BẬT/TẮT HỆ THỐNG PIR
  // ==========================
  bool alarmBtn = digitalRead(alarmButton);

  if (alarmBtn == LOW && lastAlarmBtn == HIGH) {
    if (millis() - lastButtonTime > debounceDelay) {
      systemOn = !systemOn;
      noTone(speakerPin);
      digitalWrite(alarmLed, LOW);
      lastButtonTime = millis();
    }
  }
  lastAlarmBtn = alarmBtn;

  // ==========================
  // 3️⃣ ĐỌC PIR
  // ==========================
  detected = (digitalRead(pirPin) == HIGH);

  // ==========================
  // 4️⃣ HIỂN THỊ LCD (ĐÃ CHỈNH KHÔNG NHÁY)
  // ==========================

  // --- CHỈ CẬP NHẬT DÒNG 2 ---
  // lcd.setCursor(0, 1);
  // lcd.print("                ");  // clear line

  if (!systemOn) {
    lcd.setCursor(12, 2);
    lcd.print("CB:OFF");
    noTone(speakerPin);
    digitalWrite(alarmLed, LOW);
  }
  else {
    if (detected) {
      // lcd.setCursor(2, 2);
      // lcd.print("Phat hien nguoi");
      lcd.setCursor(12, 2);
      lcd.print("CB:ON ");
      tone(speakerPin, 2000);
      digitalWrite(alarmLed, HIGH);
    }
    else {
      lcd.setCursor(12, 2);
      lcd.print("CB:ON ");
      noTone(speakerPin);
      digitalWrite(alarmLed, LOW);
    }
  }

  lcd.setCursor(2, 2);  
if (ledState) {
    lcd.print("LED:ON    ");
} else {
    lcd.print("LED:OFF");
}

  // ==========================
  // 5️⃣ NÚT ĐIỀU KHIỂN LED
  // ==========================
  bool currentBtn = digitalRead(BTN_LED);

  if (currentBtn == LOW && lastBtnLed == HIGH) {
    ledState = !ledState;
    delay(150);
  }

  lastBtnLed = currentBtn;

  // ==========================
  // 6️⃣ CẬP NHẬT LED BLUETOOTH
  // ==========================
  digitalWrite(LED_PIN, ledState ? HIGH : LOW);
}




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



