#include <SoftwareSerial.h>
SoftwareSerial BT(2, 3); // RX, TX (HC-06 연결)

int soilPin = A0;       // 토양 수분 센서 입력
int relayPin = 8;       // 릴레이 제어 핀
int soilValue = 0;      // 아날로그 값 저장
int threshold = 500;    // 건조 임계값 (값이 클수록 건조)
bool pumpState = false;

void setup() {
  Serial.begin(9600);
  BT.begin(9600);       // 블루투스 시리얼 시작
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH);  // 릴레이 OFF (HIGH=OFF, LOW=ON)
  Serial.println("🌱 Smart Solar Water Gardener System Start");
}

void loop() {
  soilValue = analogRead(soilPin);
  Serial.print("Soil Moisture: ");
  Serial.println(soilValue);

  // 토양 상태 판단
  if (soilValue > threshold) {
    // 너무 건조하면 펌프 작동
    digitalWrite(relayPin, LOW);  // 릴레이 ON
    pumpState = true;
    Serial.println("💧 Pump ON (Soil dry)");
  } else {
    // 충분히 촉촉하면 펌프 OFF
    digitalWrite(relayPin, HIGH); // 릴레이 OFF
    pumpState = false;
    Serial.println("✅ Pump OFF (Soil wet)");
  }

  // 스마트폰으로 데이터 전송
  BT.print("Soil: ");
  BT.print(soilValue);
  BT.print(" | Pump: ");
  BT.println(pumpState ? "ON" : "OFF");

  // (선택) 스마트폰에서 'ON'/'OFF' 명령 받기
  if (BT.available()) {
    char cmd = BT.read();
    if (cmd == 'O') { // 강제 펌프 ON
      digitalWrite(relayPin, LOW);
      pumpState = true;
    } else if (cmd == 'F') { // 강제 펌프 OFF
      digitalWrite(relayPin, HIGH);
      pumpState = false;
    }
  }

  delay(2000);  // 2초마다 측정
}
