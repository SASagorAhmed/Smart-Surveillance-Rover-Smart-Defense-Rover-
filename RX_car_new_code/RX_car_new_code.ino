/*
  Receiver Code (Robot)
  Listens for movement commands and responds with feedback.
*/
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Servo.h>

Servo scanServo;
Servo targetServo;
Servo upServo;

RF24 radio(A0, A1);                                // CE, CSN
const byte addresses[][6] = { "00001", "00002" };  //Setting the two addresses. One for transmitting and one for receiving
char text;

#define leftMotor1 10
#define leftMotor2 9
#define rightMotor1 8
#define rightMotor2 7


#define GAS_SENSOR A3
#define TRIGGER_PIN A4
#define METAL_PIN A5

#define TRIG_PIN 4
#define ECHO_PIN 2

long duration;
int distance;
bool objectDetected = false;
bool stopServo = false;

int pos = 0;

void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.openWritingPipe(addresses[0]);     //Setting the address at which we will send the data
  radio.openReadingPipe(1, addresses[1]);  //Setting the address at which we will receive the data
  radio.setPALevel(RF24_PA_MIN);


  upServo.attach(3);
  scanServo.attach(5);
  targetServo.attach(6);

  upServo.write(180);
  scanServo.write(85);
  targetServo.write(70);

  //pinMode(servo, OUTPUT);

  pinMode(leftMotor1, OUTPUT);
  pinMode(leftMotor2, OUTPUT);
  pinMode(rightMotor1, OUTPUT);
  pinMode(rightMotor2, OUTPUT);
  pinMode(METAL_PIN, INPUT);
  pinMode(GAS_SENSOR, INPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(TRIGGER_PIN, OUTPUT);
  digitalWrite(TRIGGER_PIN, HIGH);

  Stop();
}

void loop() {


  // ================= METAL DETECTED =================
  if (digitalRead(METAL_PIN) == HIGH) {

    // STOP CAR
    Stop();
    delay(500);

    // SEND ALERT
    radio.stopListening();

    // SEND ALERT 10 TIMES IN 1500ms
    for (int i = 0; i < 20; i++) {
      text = '5';
      radio.stopListening();
      radio.write(&text, sizeof(text));
      Serial.print("Metal detected! Count: ");
      Serial.println(i + 1);
      delay(50);  // 10 × 150ms = 1500ms
    }

    // WAIT FOR COMMAND
    radio.startListening();

    while (digitalRead(METAL_PIN) == HIGH) {

      if (radio.available()) {
        radio.read(&text, sizeof(text));
        Serial.print("Received: ");
        Serial.println(text);

        // ONLY BACKWARD ALLOWED
        if (text == '2') {
          Backward();
          delay(300);
          Stop();
        }

        else {
          Stop();
        }
      }
    }
  }

  else if (digitalRead(METAL_PIN) == LOW) {
    if (Serial.available() > 0) {
      text = Serial.read();
      ExecuteCommand(text);
    }
    radio.startListening();
    if (radio.available()) {
      radio.read(&text, sizeof(text));
      Serial.println(text);
      ExecuteCommand(text);
    }

    if (digitalRead(GAS_SENSOR) == LOW) {
      radio.stopListening();
      text = '6';
      radio.write(&text, sizeof(text));
      Serial.println("Gas detected!");
    }
  }
}

void ExecuteCommand(char command) {
  switch (command) {
    case '1':
      distance = getDistance();
      if (distance > 30 || distance < 5) {
        Forward();
        text = 0;
      } else Stop();
      break;
    case '2':
      Backward();
      text = 0;
      break;
    case '4':
      Left();
      text = 0;
      break;
    case '3':
      Right();
      text = 0;
      break;
    case '7':
      servoControl();
      text = 0;
      break;
    case '8':
      stopServo = true;
      break;
    case '9':
      autoControl();
      text = 0;
      break;
    case 'O':
      Stop();
      text = 0;
      break;
    default:
      Stop();
      text = 0;
      break;
  }
  delay(100);
  Stop();
}

void CheckMetalDetection() {
  if (digitalRead(METAL_PIN) == HIGH) {
    radio.stopListening();
    text = '5';
    radio.write(&text, sizeof(text));
    //Serial.println("Mine detected!");
  }
}

void Stop() {
  digitalWrite(leftMotor1, LOW);
  digitalWrite(leftMotor2, LOW);
  digitalWrite(rightMotor1, LOW);
  digitalWrite(rightMotor2, LOW);
}

void Forward() {
  digitalWrite(leftMotor1, LOW);
  digitalWrite(leftMotor2, HIGH);
  digitalWrite(rightMotor1, LOW);
  digitalWrite(rightMotor2, HIGH);
}

void Backward() {
  digitalWrite(leftMotor1, HIGH);
  digitalWrite(leftMotor2, LOW);
  digitalWrite(rightMotor1, HIGH);
  digitalWrite(rightMotor2, LOW);
}

void Left() {
  digitalWrite(leftMotor1, HIGH);
  digitalWrite(leftMotor2, LOW);
  digitalWrite(rightMotor1, LOW);
  digitalWrite(rightMotor2, HIGH);
}

void Right() {
  digitalWrite(leftMotor1, LOW);
  digitalWrite(leftMotor2, HIGH);
  digitalWrite(rightMotor1, HIGH);
  digitalWrite(rightMotor2, LOW);
}

void servoControl() {

  stopServo = false;

  // -------- RIGHT TO LEFT --------
  for (pos = 160; pos >= 15; pos--) {

    if (stopServo) break;

    if (radio.available()) {
      radio.read(&text, sizeof(text));
      if (text == '8') {
        Serial.println("Servo Stopped");
        stopServo = true;
        break;
      }
    }

    scanServo.write(pos);
    distance = getDistance();

    if (distance > 5 && distance < 35) {

      scanServo.write(pos);
      targetServo.write(pos);
      upServo.write(100);
      delay(500);

      Serial.println("Object Detected!");
      if (digitalRead(GAS_SENSOR) == LOW) {
        radio.stopListening();
        for (int i = 0; i < 10; i++)
        {
        text = 'T';
        radio.write(&text, sizeof(text));
        }
      }

      else if (digitalRead(GAS_SENSOR) == HIGH) {
        digitalWrite(TRIGGER_PIN, LOW);
        delay(1500);
        digitalWrite(TRIGGER_PIN, HIGH);
      }

      delay(3000);
      upServo.write(180);
      targetServo.write(70);
      break;
    }

    delay(15);
  }

  // -------- LEFT TO RIGHT --------
  for (pos = 15; pos <= 160; pos++) {

    if (stopServo) break;

    if (radio.available()) {
      radio.read(&text, sizeof(text));

      if (text == '8') {
        Serial.println("Servo Stopped");
        stopServo = true;
        break;
      }
    }

    scanServo.write(pos);

    distance = getDistance();

    if (distance > 5 && distance < 35) {

      scanServo.write(pos);
      targetServo.write(pos);
      upServo.write(100);
      delay(500);

      Serial.println("Object Detected!");
      if (digitalRead(GAS_SENSOR) == LOW) {
        radio.stopListening();
        for (int i = 0; i < 10; i++)
        {
        text = 'T';
        radio.write(&text, sizeof(text));
        }
      }

      else if (digitalRead(GAS_SENSOR) == HIGH) {
        digitalWrite(TRIGGER_PIN, LOW);
        delay(1500);
        digitalWrite(TRIGGER_PIN, HIGH);
      }

      delay(3000);
      upServo.write(180);
      targetServo.write(70);
      break;
    }
    delay(15);
  }
}

void autoControl() {
 distance = getDistance();

    if (distance > 5 && distance < 25){
     Stop();
     Serial.println("Object Detected!");
      radio.stopListening();
        for (int i = 0; i < 10; i++)
        {
        text = 'T';
        radio.write(&text, sizeof(text));
        }
    }
    else  Forward();
  
}


int getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 5000);
  distance = duration * 0.034 / 2;
  Serial.println(distance);
  delay(10);

  return distance;
}
