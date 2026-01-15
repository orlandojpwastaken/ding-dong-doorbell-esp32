# ESP32 Doorbell Camera

A simple ESP32-based doorbell system with camera streaming, button press detection, and buzzer sounds.

## Features

- **Live Camera Stream** - MJPEG video streaming over WiFi
- **Doorbell Button** - Physical button with debounce handling
- **Ding-Dong Sound** - Two-tone buzzer sequence on button press
- **Web Interface** - Control camera settings and view stream from browser
- **LED Flash** - Optional camera flash for low-light conditions

## Hardware Requirements

- ESP32-CAM (AI-Thinker module recommended)
- Push button (connected to GPIO 14)
- Passive buzzer (connected to GPIO 15)
- Power supply (5V recommended)

## Wiring

| Component | GPIO Pin |
|-----------|----------|
| Button    | GPIO 14  |
| Buzzer    | GPIO 15  |
| LED Flash | GPIO 4   |

## Setup

1. **Install Arduino IDE** with ESP32 board support
2. **Configure WiFi** - Edit `ding_dong_doorbell.ino`:
   ```cpp
   static const char* ssid = "YOUR_WIFI_SSID";
   static const char* password = "YOUR_WIFI_PASSWORD";
   ```
3. **Select Board** - Tools → Board → ESP32 Arduino → AI Thinker ESP32-CAM
4. **Upload** the sketch to your ESP32-CAM

## Usage

After uploading and powering on:
1. Open Serial Monitor (115200 baud) to see the IP address
2. Navigate to the IP address in your web browser
3. Press the doorbell button to trigger the ding-dong sound
4. Use the web interface to adjust camera settings

## Web Interface

Access the camera stream and controls at `http://<ESP32_IP_ADDRESS>/`

Available endpoints:
- `/` - Main camera interface
- `/stream` - MJPEG video stream
- `/capture` - Single image capture
- `/control` - Camera settings control
- `/status` - Camera status JSON

## License

Based on Espressif ESP32 camera examples (Apache 2.0 License)
