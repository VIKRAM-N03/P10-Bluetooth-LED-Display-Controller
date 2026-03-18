#include <DMD.h>
#include <TimerOne.h>
#include "SystemFont5x7.h"
#include <SoftwareSerial.h>

#define DISPLAYS_ACROSS 1
#define DISPLAYS_DOWN 1

DMD dmd(DISPLAYS_ACROSS, DISPLAYS_DOWN);

// Bluetooth pins
SoftwareSerial BT(2, 3); // RX, TX

String message = "WELCOME ";

void ScanDMD() {
  dmd.scanDisplayBySPI();
}

void setup() {
  Timer1.initialize(5000);
  Timer1.attachInterrupt(ScanDMD);

  dmd.clearScreen(true);

  BT.begin(9600);
  Serial.begin(9600);
}

void loop() {

  // 📥 Receive message from phone
  if (BT.available()) {
    message = BT.readStringUntil('\n');  // better control
    message += "   "; // spacing
    Serial.println(message);
  }

  // 🔴 Display scrolling text
  for (int i = 0; i < (message.length() * 6); i++) {
    dmd.clearScreen(true);
    dmd.drawMarquee(message.c_str(), message.length(), (32 - i), 0);
    delay(150); // speed
  }
}