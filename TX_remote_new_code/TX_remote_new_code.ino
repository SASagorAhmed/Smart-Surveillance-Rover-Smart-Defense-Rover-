#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// -------- OLED --------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// -------- NRF --------
RF24 radio(9, 10);
const byte addresses[][6] = { "00001", "00002" };

char text;

// -------- PINS --------
#define BUTTON_UP 3
#define BUTTON_DOWN 5
#define BUTTON_LEFT 2
#define BUTTON_RIGHT 4
#define BUZZER_PIN 6
#define AUTO_MODE A1
#define TRIGGER A2

unsigned long lastActivityTime = 0;
const int displayTimeout = 1500;  // 1.5 seconds
bool metalAlarm = false;

void setup() {
  Serial.begin(9600);

  // OLED init
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while (1)
      ;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  // NRF
  radio.begin();
  radio.openWritingPipe(addresses[1]);
  radio.openReadingPipe(1, addresses[0]);
  radio.setPALevel(RF24_PA_LOW);

  // PINS
  pinMode(BUTTON_UP, INPUT_PULLUP);
  pinMode(BUTTON_DOWN, INPUT_PULLUP);
  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(AUTO_MODE, INPUT_PULLUP);
  pinMode(TRIGGER, INPUT_PULLUP);

  showMessage("System Ready");
}

void loop() {

  bool buttonPressed = (digitalRead(BUTTON_UP) == 0 || digitalRead(BUTTON_DOWN) == 0 || digitalRead(BUTTON_LEFT) == 0 || digitalRead(BUTTON_RIGHT) == 0
                        || digitalRead(AUTO_MODE) == 0 || digitalRead(TRIGGER) == 0);

  if (buttonPressed) {
    SendDATA();
    lastActivityTime = millis();  // update activity
  } 
  
  else {
    radio.startListening();

    if (radio.available()) {
      radio.read(&text, sizeof(text));
      Serial.println(text);

      display.clearDisplay();
      display.setCursor(0, 0);
      display.print("Received: ");
      display.println(text);

      if (text == '5') {
        metalAlarm = true;
        display.clearDisplay();
        display.setCursor(0, 0);

        display.println("!!! WARNING !!!");
        display.println("");
        display.println("Mine Detected!");
        display.display();
      }

      else if (text == '6') {

        display.println("Gas Detected!");

        digitalWrite(BUZZER_PIN, HIGH);
        delay(300);
        digitalWrite(BUZZER_PIN, LOW);
      }

       else if (text == 'T') {

        display.println("Target Detected!");

        digitalWrite(BUZZER_PIN, HIGH);
        delay(300);
        digitalWrite(BUZZER_PIN, LOW);
      }

      display.display();

      lastActivityTime = millis();
    }
  }

  // -------- METAL ALARM CONTROL --------

  if (metalAlarm) {

    // Keep buzzer ON
    digitalWrite(BUZZER_PIN, HIGH);

    // Stop alarm if DOWN button pressed
    if (digitalRead(BUTTON_DOWN) == LOW) {

      metalAlarm = false;

      digitalWrite(BUZZER_PIN, LOW);

      display.clearDisplay();
      display.setCursor(0, 0);
      display.println("Mine Alarm OFF");
      display.display();

      delay(300);

      lastActivityTime = millis();
    }
  }

  // -------- AUTO CLEAR DISPLAY --------
  if (!metalAlarm) {
    if (millis() - lastActivityTime > displayTimeout) {
    display.clearDisplay();
    display.display();
  }
}
}

void SendDATA() {

  radio.stopListening();

  display.clearDisplay();
  display.setCursor(0, 0);

  if (digitalRead(BUTTON_UP) == 0) {
    text = '1';
    display.println("UP Pressed");
  } else if (digitalRead(BUTTON_DOWN) == 0) {
    text = '2';
    display.println("DOWN Pressed");
  } else if (digitalRead(BUTTON_LEFT) == 0) {
    text = '3';
    display.println("LEFT Pressed");
  } else if (digitalRead(BUTTON_RIGHT) == 0) {
    text = '4';
    display.println("RIGHT Pressed");
  } else if (digitalRead(AUTO_MODE) == 0 && digitalRead(TRIGGER) == 1) {
    text = '7';
    display.println("Scan Mode Activated");
  } else if (digitalRead(AUTO_MODE) == 1 && digitalRead(TRIGGER) == 1) {
    text = '8';
  } else if (digitalRead(AUTO_MODE) == 0 && digitalRead(TRIGGER) == 0) {
    text = '9';
    display.println("Auto Run Activated");
  } else if (digitalRead(AUTO_MODE) == 1 && digitalRead(TRIGGER) == 0) {
    text = 'O';
    display.println("Auto Run Stopped");
  }
 

  radio.write(&text, sizeof(text));
  Serial.println(text);

  display.display();
  delay(100);
}

void showMessage(String msg) {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println(msg);
  display.display();
}
