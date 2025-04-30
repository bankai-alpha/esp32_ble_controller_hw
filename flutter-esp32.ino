#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b" //Replace with your service uuid
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8" //Replace with your characteristic uuid

const int ledPin = 2; // Built-in LED on many ESP32 boards

BLEServer *server = nullptr;
BLEAdvertising *advertising = nullptr;

class LEDCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pChar) {
    const String value = pChar->getValue();
    Serial.print("Received: ");
    Serial.println(value.c_str());

    if (value == "ON") {
      digitalWrite(ledPin, HIGH);
      Serial.println("LED ON");
    } else if (value == "OFF") {
      digitalWrite(ledPin, LOW);
      Serial.println("LED OFF");
    }
  }
};

// 🔌 Callback for BLE connect/disconnect
class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) {
    Serial.println("Client connected");
  }

  void onDisconnect(BLEServer* pServer) {
    Serial.println("Client disconnected, restarting advertising...");
    delay(100);  // Small delay helps with stability
    advertising->start();
  }
};

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);

  BLEDevice::init("ESP32-BLE");
  server = BLEDevice::createServer();
  server->setCallbacks(new MyServerCallbacks()); // 🔌 Set callbacks

  BLEService *service = server->createService(SERVICE_UUID);
  BLECharacteristic *charac = service->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_WRITE
  );

  charac->setCallbacks(new LEDCallbacks());
  service->start();

  advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(SERVICE_UUID);
  advertising->start();

  Serial.println("BLE Ready. Waiting for connection...");
}

void loop() {
  delay(1000);
}
