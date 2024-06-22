// Delivery Robot


#include <TM1637Display.h>
#include <SoftwareSerial.h>

#define CLK 2  // Clock pin
#define DIO 4  // Data pin


SoftwareSerial mySerial(12, 13);

#define ENA 5
#define ENB 6

#define IN1 7
#define IN2 8
#define IN3 9
#define IN4 11

#define PLAYBACK_PIN 3 

#define TRIG_PIN A5  
#define ECHO_PIN A4  

unsigned char carSpeed = 120;
unsigned char carSpeed1 = 146;

bool isPoweredOn = true;  // State variable to check if the robot should be running
const int thresholdDistance = 20;  // Distance threshold to detect obstacles
unsigned long startTime;
unsigned long runTime = 4000;  // Time to move forward (in milliseconds)
unsigned long stopTime = 0;  // Time spent stopped due to obstacle
unsigned long remainingTime = 0;  // Remaining time after obstacle
char t ; //for bluetooth controll

TM1637Display display(CLK, DIO);

long readUltrasonicDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = duration * 0.034 / 2;
  return distance;
}

void forward() { 
  // Forward
  if (!isPoweredOn) return;
  analogWrite(ENA, carSpeed);
  analogWrite(ENB, carSpeed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void back() {
  //Back
  if (!isPoweredOn) return;
  analogWrite(ENA, carSpeed1);
  analogWrite(ENB, carSpeed1);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void left() {
  //Left
  if (!isPoweredOn) return;
  analogWrite(ENA, carSpeed1);
  analogWrite(ENB, carSpeed1);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH); 
}

void right() {
  //Right
  if (!isPoweredOn) return;
  analogWrite(ENA, carSpeed1);
  analogWrite(ENB, carSpeed1);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stop() {
  //Stop
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void powerOff() {
  stop();
  isPoweredOn = false;
  Serial.println("Power Off");
}

void setup() {
  Serial.begin(9600);
  Serial.begin(9600);
  mySerial.begin(9600);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(PLAYBACK_PIN, OUTPUT);  
  pinMode(TRIG_PIN, OUTPUT);      
  pinMode(ECHO_PIN, INPUT);       
  display.setBrightness(0x0f);
  stop();
  display.showNumberDec(0000);
  delay(7000);
}

void announceMessage() {
  // Play Buzzer
  if (true) {
    digitalWrite(PLAYBACK_PIN, HIGH);  
    delay(1000); 
    digitalWrite(PLAYBACK_PIN, LOW);   
  }
}


void moveWithObstacleCheck(void (*movementFunc)(), unsigned long duration) {
  startTime = millis();
  unsigned long elapsedTime = 0; //start to stop time
  unsigned long totalElapsedTime = 0; //cumulative time of stopping
  bool obstacleDetected = false; 

  while (totalElapsedTime < duration) {
    long distance = readUltrasonicDistance();

    if (distance < thresholdDistance) {
      stop();
      Serial.println("Stopped! Obstacle detected within 20 cm.");
      elapsedTime = millis() - startTime;
      totalElapsedTime += elapsedTime;
      obstacleDetected = true;

      while (distance < thresholdDistance) {
        announceMessage();
        distance = readUltrasonicDistance();
        delay(10);
      }

      obstacleDetected = false;
      startTime = millis(); // Reset start time after obstacle is cleared
    }

    if (!obstacleDetected) {
      movementFunc();
      elapsedTime = millis() - startTime;
      totalElapsedTime += elapsedTime;
      startTime = millis(); // Reset start time after each iteration
    }
  }
  stop();
}


void loop() {
  int distance = readUltrasonicDistance();
  if (isPoweredOn) {
    if (distance < thresholdDistance) {  // Stop if an obstacle is detected within 20 cm
      stop();
      while (distance < thresholdDistance) {
        announceMessage();        
        distance = readUltrasonicDistance();
        delay(10);
      }
    }
    else {
      if (mySerial.available() ) {
        while(true){
          t = mySerial.read();
          delay(1000);
          if(t == '1'|| t == '2'|| t == '3'|| t == '4'|| t == '5'|| t == '6'){
              break;
          }
        }

      }
      if (t == '1') {
        t = '0';
        display.showNumberDec(0001);
        moveWithObstacleCheck(forward, 2000);
        stop();
        // Send '1' to the receiver Arduino
        

        //Wait for "door closed" message from the receiver Arduino
        while (true) {
            Serial.println("01");
            delay(1000);
            String message = Serial.readStringUntil('\n');
            Serial.println(message);
            if (message.startsWith("doorclosed")) {
              break;
            }
          
        }

        // Perform  receiving "door closed"
        moveWithObstacleCheck(back, 2000);
        stop();
        delay(700);
      }
 
      else if(t == '2'){   
        t = '0';
        display.showNumberDec(0002);
        moveWithObstacleCheck(forward, 3000);
        stop();
        // Send '1' to the receiver Arduino
        

        //Wait for "door closed" message from the receiver Arduino
        while (true) {
            Serial.println("01");
            delay(1000);
            String message = Serial.readStringUntil('\n');
            Serial.println(message);
            if (message.startsWith("doorclosed")) {
              break;
            }
          
        }

        // Perform  receiving "door closed"
        moveWithObstacleCheck(back, 3000);
        stop();
        delay(700);
      }
 
      else if(t == '3'){   
        t = '0';
        display.showNumberDec(0003);
        moveWithObstacleCheck(forward, 4000);
        stop();
        // Send '1' to the receiver Arduino
        

        //Wait for "door closed" message from the receiver Arduino
        while (true) {
            Serial.println("01");
            delay(1000);
            String message = Serial.readStringUntil('\n');
            Serial.println(message);
            if (message.startsWith("doorclosed")) {
              break;
            }
          
        }

        // Perform  receiving "door closed"
        moveWithObstacleCheck(back, 4000);
        stop();
        delay(700);
      }
 
      else if(t == '4'){      
        display.showNumberDec(0004);
        moveWithObstacleCheck(forward, 4000);
        stop();
        delay(500);
        moveWithObstacleCheck(right, 1000);
        stop();
        delay(500);
        moveWithObstacleCheck(forward, 1000);
        stop();
        delay(500);
        moveWithObstacleCheck(right, 1000);
        stop();
        delay(500);
        // Send '1' to the receiver Arduino
        

        //Wait for "door closed" message from the receiver Arduino
        while (true) {
            Serial.println("01");
            delay(1000);
            String message = Serial.readStringUntil('\n');
            Serial.println(message);
            if (message.startsWith("doorclosed")) {
              break;
            }
          
        }

        // Perform  receiving "door closed"
        moveWithObstacleCheck(forward, 4000);
        stop();
        delay(500);
        moveWithObstacleCheck(right, 1000);
        stop();
        delay(700);
        moveWithObstacleCheck(forward, 1000);
        stop();
        delay(500);
        moveWithObstacleCheck(right, 1000);
        stop();
        delay(700);
      }
      
      else if(t == '5'){      
      t = '0';
        display.showNumberDec(0005);
        moveWithObstacleCheck(forward, 4000);
        stop();
        delay(500);
        moveWithObstacleCheck(right, 1000);
        stop();
        delay(500);
        moveWithObstacleCheck(forward, 1000);
        stop();
        delay(500);
        moveWithObstacleCheck(right, 1000);
        stop();
        delay(500);
        moveWithObstacleCheck(forward, 1000);
        stop();
        delay(500);
        // Send '1' to the receiver Arduino
        

        //Wait for "door closed" message from the receiver Arduino
        while (true) {
            Serial.println("01");
            delay(1000);
            String message = Serial.readStringUntil('\n');
            Serial.println(message);
            if (message.startsWith("doorclosed")) {
              break;
            }
          
        }

        // Perform  receiving "door closed"
        moveWithObstacleCheck(forward, 3000);
        stop();
        delay(500);
        moveWithObstacleCheck(right, 1000);
        stop();
        delay(700);
        moveWithObstacleCheck(forward, 1000);
        stop();
        delay(500);
        moveWithObstacleCheck(right, 1000);
        stop();
        delay(700);
      }

      else if(t == '6'){      
      t = '0';
        display.showNumberDec(0006);
        moveWithObstacleCheck(forward, 4000);
        stop();
        delay(500);
        moveWithObstacleCheck(right, 1000);
        stop();
        delay(500);
        moveWithObstacleCheck(forward, 1000);
        stop();
        delay(500);
        moveWithObstacleCheck(right, 1000);
        stop();
        delay(500);
        moveWithObstacleCheck(forward, 2000);
        stop();
        delay(500);
        // Send '1' to the receiver Arduino
        

        //Wait for "door closed" message from the receiver Arduino
        while (true) {
            Serial.println("01");
            delay(1000);
            String message = Serial.readStringUntil('\n');
            Serial.println(message);
            if (message.startsWith("doorclosed")) {
              break;
            }
          
        }

        // Perform  receiving "door closed"
        moveWithObstacleCheck(forward, 2000);
        stop();
        delay(500);
        moveWithObstacleCheck(right, 1000);
        stop();
        delay(700);
        moveWithObstacleCheck(forward, 1000);
        stop();
        delay(500);
        moveWithObstacleCheck(right, 1000);
        stop();
        delay(700);
      }
    }
  }
}
