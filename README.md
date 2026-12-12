# ESP32 ML Object Detection Controller

An ESP32 firmware that exposes a small HTTP API to control an LED. A browser-based object detection app calls this API to trigger hardware actions when objects are detected.

## How It Works

1. The ESP32 runs a Wi-Fi web server and waits for requests.
2. A web app runs object detection in the browser.
3. When the app needs to act, it sends an HTTP request to the ESP32.

## API Endpoints

| Endpoint | Description |
|---|---|
| `GET /led?state=on` | Turn the LED on |
| `GET /led?state=off` | Turn the LED off |
| `GET /led?state=blink` | Blink the LED 6 times |
| `GET /ping` | Health check, returns `pong` |
| `GET /status` | Current LED state as JSON |

## Hardware

- ESP32 development board
- LED (built-in or external, see the pin setting in the sketch)
- USB cable

## Getting Started

1. Open `esp32_object_detection_1.ino` in the Arduino IDE.
2. Select your ESP32 board and COM port.
3. Enter your Wi-Fi name and password in the sketch, then upload it.
4. Open the Serial Monitor at **9600 baud** to see the ESP32's IP address.
5. Test in a browser: `http://<ESP32-IP>/ping` should show `pong`.

## Project Files

## Notes

The web interface that works with this firmware is not included in this repo. The sketch's header refers to `ml_object_detection_v7_mobile.html`.

## Author

**Shubanitha Chakkaravarthi**: Electronics and Communication Engineering student
[GitHub](https://github.com/ShubanithaChakkaravarthi) · [LinkedIn](https://linkedin.com/in/shubanitha-chakkaravarthi-46540b338)
