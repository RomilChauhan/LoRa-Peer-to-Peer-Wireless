#include <Wire.h>
#include "HT_SSD1306Wire.h"
#include <RadioLib.h>
 
static SSD1306Wire display(0x3c, 500000, SDA_OLED, SCL_OLED, GEOMETRY_128_64, RST_OLED);
 
// Heltec WiFi LoRa 32 V3 SX1262
SX1262 radio = new Module(5, 14, 12, 13);
 
int counter = 0;
 
void VextON() {
  pinMode(Vext, OUTPUT);
  digitalWrite(Vext, LOW);
}
 
void showText(String line1, String line2 = "", String line3 = "") {
  display.clear();
  display.setTextAlignment(TEXT_ALIGN_LEFT);
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, line1);
  display.drawString(0, 16, line2);
  display.drawString(0, 32, line3);
  display.display();
}
 
void setup() {
  Serial.begin(115200);
  delay(1000);
 
  VextON();
  delay(100);
 
  display.init();
  display.setContrast(255);
  showText("Heltec V3", "Starting...", "");
 
  int state = radio.begin(915.0);
 
  if (state == RADIOLIB_ERR_NONE) {
    Serial.println("LoRa init success");
    showText("Heltec V3", "LoRa init OK", "TX Ready");
  } else {
    Serial.print("LoRa init failed, code: ");
    Serial.println(state);
    showText("Heltec V3", "LoRa init FAIL", String(state));
    while (true) {
      delay(100);
    }
  }
 
  delay(1500);
}
 
void loop() {
  String msg = "Hello " + String(counter);
 
  Serial.print("Sending: ");
  Serial.println(msg);
 
  showText("Transmitter", "Sending:", msg);
 
  int state = radio.transmit(msg);
 
  if (state == RADIOLIB_ERR_NONE) {
    Serial.println("Transmit success");
    showText("Transmitter", "Sent OK", msg);
  } else {
    Serial.print("Transmit failed, code: ");
    Serial.println(state);
    showText("Transmitter", "Send FAIL", String(state));
  }
 
  counter++;
  delay(3000);
}
