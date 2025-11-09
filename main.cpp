#include <Arduino.h>
#include <ModbusMaster.h>

HardwareSerial RS485Serial(1);
ModbusMaster node;

struct {
  float suhu;
  float kelembapan;
} sensorData;

bool sensorSiap = false;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\nRead sensor RS485 Modbus RTU...");
  RS485Serial.begin(9600, SERIAL_8N1, 16, 17);
  node.begin(4, RS485Serial);
}

void loop() {
  uint8_t result;
  uint16_t hum, temp;

  result = node.readInputRegisters(0x0000, 2);

  if (result == node.ku8MBSuccess) {
    hum = node.getResponseBuffer(0);
    temp = node.getResponseBuffer(1);

    sensorData.kelembapan = hum / 10.0;
    sensorData.suhu = temp / 10.0;
    sensorSiap = true;

    Serial.println("✅ INFO : Humidity : " + String(sensorData.kelembapan, 1) +
                   " % | Temperature : " + String(sensorData.suhu, 1) + " °C");
  } else {
    Serial.println("❌ FAIL : Failed to read sensor!! Code: " + String(result));
    sensorSiap = false;
  }
  delay(2000);
}
