// THIS CODE IS MEANT TO MIMMICK A CAR'S CAMERA SENSOR WHILE IT IS IN REVERSE, USING A ULTRASONIC SENSOR AND 8 LEDs CONNECTED BY A 74HC595 IC SHIFT REGISTER
//    WHEN AN OBJECT IS DETECTED FAR AWAY, GREEN LEDs WILL SHINE
//    WHEN AN OBJECT IS MODERATELY CLOSE, GREEN LEDs SHUT OFF AND YELLOW LEDs TURN ON
//    WHEN AN OBJECT IS REALLY CLOSE, YELLOW LEDs WILL TURN OFF AND RED LEDs WILL TURN ON
//    WHEN AN OBJECT IS AS CLOSE AS POSSIBLE, BOTH RED LEDs WILL FLASH RAPIDLY



const int latchPin = 6;
const int clockPin = 5; 
const int dataPin = 7;

const int trigPin = 10;
const int echoPin = 11;

byte leds;

int index;

void setup() {
 
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);
  leds = 0;
}

void loop() {

  long duration, inches, cm;

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);             
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  inches = microsecondsToInches(duration);
  
  Serial.print(inches);
  Serial.println("in, "); 
  delay(10);              

  //First green
  if (inches <= 40 && inches > 35)
  {
    leds = 0;
    updateShiftRegister();
    bitSet(leds, 0);
    updateShiftRegister();
  }


  //Second green
  else if (inches <= 35 && inches > 30)
  {
    leds = 0;
    updateShiftRegister();
    for (index = 0; index < 2; index++) 
      {
        bitSet(leds, index);
        updateShiftRegister();
      }
  }

  //First Blue
  else if (inches <= 30 && inches > 25)
  {
    leds = 0;
    updateShiftRegister();
    bitSet(leds, 2);
    updateShiftRegister();
  }


  //Second Blue
  else if (inches <= 25 && inches > 20)
  {
    leds = 0;
    updateShiftRegister();
    for (index = 2; index < 4; index++)  
      {
        bitSet(leds, index);
        updateShiftRegister();
      }
  }

  //First Orange
  else if (inches <= 20 && inches > 15)
  {
    leds = 0;
    updateShiftRegister();
    bitSet(leds, 4);
    updateShiftRegister();
  }

  //Second Orange
  else if (inches <= 15 && inches > 10)
  {
    leds = 0;
    updateShiftRegister();
    for (index = 4; index < 6; index++)  
      {
        bitSet(leds, index);
        updateShiftRegister();
      }
  }

  //First Red
  else if (inches <= 10 && inches > 5)
  {
    leds = 0;
    updateShiftRegister();
    bitSet(leds, 6);
    updateShiftRegister();
  }

  //Second Red
  else if (inches <= 5 && inches > 2)
  {
    leds = 0;
    updateShiftRegister();
    for (index = 6; index < 8; index++)  
      {
        bitSet(leds, index);
        updateShiftRegister();
      }
  }

  //Blinking Reds
  else if (inches <= 2 && inches >= 0)
  {
    leds = 0;
    updateShiftRegister();
    delay(50);
    for (index = 6; index < 8; index++)  
      {
        bitSet(leds, index);
        updateShiftRegister();
      }
    delay(50);
  }

  else
  {
    leds = 0;
    updateShiftRegister();
  }
}

void updateShiftRegister() {
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, leds);  // MSB = most significant bit (leftmost bit)
  digitalWrite(latchPin, HIGH);
}

long microsecondsToInches(long microseconds) {
  // According to Parallax's datasheet for the PING))), there are 73.746
  // microseconds per inch (i.e. sound travels at 1130 feet per second).
  // This gives the distance travelled by the ping, outbound and return,
  // so we divide by 2 to get the distance of the obstacle.
  // See: https://www.parallax.com/package/ping-ultrasonic-distance-sensor-downloads/
  return microseconds / 74 / 2;
}
