# ESP32 — ML Object Detection Controller

Arduino sketch for an ESP32 that exposes a small HTTP API to control an LED
from a web app that runs object detection in the browser.

## Endpoints
- `GET /led?state=on|off|blink` — control the LED (blink runs 6 times)
- `GET /ping` — health check (returns `pong`)
- `GET /status` — current LED state as JSON

## Files
- `esp32_object_detection_1.ino` — the sketch.
- `docs/` — project presentation (CNN-based human detection for embedded automation) and a photo of the blinking LED test.
