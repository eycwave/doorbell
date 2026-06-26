# doorbell

An ESP32-based doorbell triggered over MQTT. 

Details: [emreyc.com/projects/doorbell](https://emreyc.com/projects/doorbell/)

## Setup

1. Copy `include/secrets.h.example` to `include/secrets.h` and fill in your credentials.
2. Install the [PlatformIO IDE](https://marketplace.visualstudio.com/items?itemName=platformio.platformio-ide) VS Code extension, then build and flash.
3. Open `app.html` in a browser and configure the same MQTT settings inside.