#include "rfid_task.h"
#include "smartplug_control.h"
MFRC522 rfid(SS_PIN, RST_PIN);
Servo myServo;

// 3 UID hợp lệ
byte authorizedUIDs[3][4] = {
  {0x2E, 0xB9, 0x75, 0x06},
  {0x51, 0x29, 0x3B, 0x02}
};

bool isAuthorized() {
  if (rfid.uid.size != 4) return false;
  for (int i = 0; i < 3; i++) {
    if (memcmp(rfid.uid.uidByte, authorizedUIDs[i], 4) == 0) {
      return true;
    }
  }
  return false;
}

void printUID() {
  Serial.print("UID: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) Serial.print("0");
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.print("(Size: ");
  Serial.print(rfid.uid.size);
  Serial.println(" bytes)");
}

void openDoor() {
  Serial.println(">>> TRUY CẬP HỢP LỆ - MỞ CỬA <<<");
  myServo.write(90);
  delay(3000);  // Giữ mở 3 giây
  myServo.write(0);
  Serial.println(">>> CỬA ĐÃ ĐÓNG LẠI <<<\n");
  // === BẬT SMARTPLUG KHI MỞ CỬA ===
    smartplug_turn_on();
}

void denyAccess() {
  Serial.println(">>> TRUY CẬP BỊ TỪ CHỐI - THẺ KHÔNG HỢP LỆ <<<\n");
}



void rfid_task(void *pvParameters) {
   
        
    
    Serial.begin(115200);
    while (!Serial);
    Serial.println("Nối dây sai.");
    SPI.begin();
    rfid.PCD_Init();

    myServo.attach(SERVO_PIN);
    myServo.write(0);
    
        while (1)
        {
            if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
                continue;  // Không có thẻ → thoát loop nhanh để DHT vẫn chạy mượt
            }
                    // === Tác vụ 1: Kiểm tra RFID (chỉ khi có thẻ mới) ===  
            Serial.println("--- ĐÃ PHÁT HIỆN THẺ MỚI (RFID) ---");
            printUID();

            if (isAuthorized()) {
                openDoor();
                first_valid_scan = true;  // Đánh dấu đã có lần quét hợp lệ đầu tiên
                Serial.println(">>> CHUYỂN SANG GỬI DỮ LIỆU MỖI 5 GIÂY <<<");
            } else {
                denyAccess();
            }

            rfid.PICC_HaltA();
            rfid.PCD_StopCrypto1();
            vTaskDelay(5000);
        }
    
}