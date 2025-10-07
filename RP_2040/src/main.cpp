#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- Дисплей ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// --- UART з ESP ---
#define RX_PIN 0  // RX (D0)
#define TX_PIN 1  // TX (D1)

void setup() {
  // Серіал для монітора
  Serial.begin(115200);

  // Серіал для ESP (UART1)
  Serial1.begin(96000);

  // Ініціалізація дисплея
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("SSD1306 not found!"));
    for (;;);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);p
  display.setCursor(0, 0);
  display.println("Waiting for data...");
  display.display();
}

void loop() {
  if (Serial1.available()) {
    String data = Serial1.readStringUntil('\n');  // Читаємо рядок від ESP
    Serial.println("From ESP: " + data);          // Вивід у Serial Monitor

    // Вивід на дисплей
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("ESP DATA:");
    display.println(data);
    display.display();
  }
}
