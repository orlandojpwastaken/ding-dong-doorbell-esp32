#include "esp_camera.h"
#include <WiFi.h>
#include "board_config.h"

// ====== GPIO ======
const int buttonPin = 14;
const int buzzerPin = 15;

// ====== WIFI ======
// wifi credentials - change these ones to your network
static const char* ssid = "PUT_YOUR_SSID_HERE";
static const char* password = "PUT_YOUR_PASSWORD_HERE";

// ===== CAMERA CONFIG (AI THINKER) =====
camera_config_t config = {
  .pin_pwdn = 32,
  .pin_reset = -1,
  .pin_xclk = 0,
  .pin_sccb_sda = 26,
  .pin_sccb_scl = 27,

  .pin_d7 = 35, .pin_d6 = 34, .pin_d5 = 39, .pin_d4 = 36,
  .pin_d3 = 21, .pin_d2 = 19, .pin_d1 = 18, .pin_d0 = 5,
  .pin_vsync = 25, .pin_href = 23, .pin_pclk = 22,

  .xclk_freq_hz = 20000000,
  .ledc_timer = LEDC_TIMER_0,
  .ledc_channel = LEDC_CHANNEL_0,

  .pixel_format = PIXFORMAT_JPEG,
  .frame_size = FRAMESIZE_QCIF,   // low-res stream for weak wifi
  .jpeg_quality = 20,
  .fb_count = 2
};

// imported functions from app_httpd.cpp
void startCameraServer();
void setupLedFlash();

// ===== DOORBELL STATES =====
volatile bool buttonPressed = false;
volatile unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 200;

bool isDinging = false;
unsigned long dingStartTime = 0;

// Function to start the ding-dong sequence
void startDingDong() {
  isDinging = true;
  dingStartTime = millis();
  Serial.println("Doorbell pressed!");
}

// Function to handle the ding-dong sound sequence
void handleDingDong() {
  if (!isDinging) return;
  unsigned long elapsed = millis() - dingStartTime;
  if (elapsed < 350) {
    // DING (1047 Hz - C6)
    tone(buzzerPin, 1047);
  } else if (elapsed < 400) {
    // Short pause
    noTone(buzzerPin);
  } else if (elapsed < 800) {
    // DONG (880 Hz - A5)
    tone(buzzerPin, 880);
  } else {
    // Done
    noTone(buzzerPin);
    digitalWrite(buzzerPin, LOW);
    isDinging = false;
  }
}

void IRAM_ATTR buttonISR() {
  unsigned long currentTime = millis();
  if (currentTime - lastDebounceTime > debounceDelay) {
    buttonPressed = true;
    lastDebounceTime = currentTime;
  }
}

// ===== SETUP =====
void setup() {
  Serial.begin(115200);

  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  attachInterrupt(digitalPinToInterrupt(buttonPin), buttonISR, FALLING);

  Serial.println("\n--- ESP32 DOORBELL ---");
  Serial.printf("Button: GPIO%d | Buzzer: GPIO%d\n", buttonPin, buzzerPin);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(300);
  Serial.print("WiFi connected: ");
  Serial.println(WiFi.localIP());

#if defined(LED_GPIO_NUM)
  pinMode(LED_GPIO_NUM, OUTPUT);
  digitalWrite(LED_GPIO_NUM, LOW);
  setupLedFlash();
#endif

  if(psramFound()) {
    config.frame_size = FRAMESIZE_VGA;
    config.jpeg_quality = 10;
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_CIF;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }

  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Camera init FAILED!");
    return;
  }

  startCameraServer();
  Serial.println("Server ready");
}

// ===== LOOP =====
void loop() {
  if (buttonPressed) {
    buttonPressed = false;
    startDingDong();
  }
  handleDingDong();
}
