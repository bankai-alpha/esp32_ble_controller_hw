# ESP32 BLE LED Control

This project allows you to control the built-in LED on an ESP32 board via Bluetooth Low Energy (BLE). By connecting to the ESP32 using a BLE-compatible app, you can send `ON` or `OFF` commands to toggle the LED.

## 🔧 Features

- BLE server on ESP32
- Accepts write commands (`ON` / `OFF`)
- Controls the onboard LED
- Auto-restarts advertising on disconnect

## 🧰 Hardware Requirements

- ESP32 development board
- USB cable for programming
- BLE-compatible mobile device (for testing)

## 📦 Libraries Used

- `BLEDevice.h`
- `BLEUtils.h`
- `BLEServer.h`

These are available in the Arduino IDE via the **ESP32 BLE Arduino** library.

## 🔌 BLE Configuration

- **Service UUID:** `4fafc201-1fb5-459e-8fcc-c5c9c331914b`
- **Characteristic UUID:** `beb5483e-36e1-4688-b7f5-ea07361b26a8`
- **Device Name:** `ESP32-BLE`
- **Characteristic Properties:** Write

## 📲 Usage

1. Upload the code to your ESP32 using the Arduino IDE.
2. Open the Serial Monitor at 115200 baud rate.
3. Use a BLE app (e.g., nRF Connect, LightBlue) on your mobile device.
4. Connect to the `ESP32-BLE` device.
5. Write `"ON"` or `"OFF"` to the characteristic to control the LED.

## 🧪 Example Output

```text
BLE Ready. Waiting for connection...
Client connected
Received: ON
LED ON
Received: OFF
LED OFF
Client disconnected, restarting advertising...

