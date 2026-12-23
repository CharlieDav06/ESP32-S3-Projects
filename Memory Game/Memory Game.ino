const int potPowerPin {1};
const int potReadingPin {2};

const int led1Pin {3};
const int led2Pin {4};
const int led3Pin {5};
const int led4Pin {6};

const int speakerPin {7};

const int buttonPin {8};

int ledNum = 1;

int count = 0;

const int maxLeds {100};
int ledOrder[maxLeds];
int userAnswer[maxLeds];

int userAnswers[maxLeds];
int correctAnswers[maxLeds];

//Array for holding pins. needed for ledLogic function
int ledPins[] {led1Pin, led2Pin, led3Pin, led4Pin};

const int hysteresis {5};

unsigned long lastBeep = 0;


//Randomly fills ledOrder array with random numbers
void ledPicker()
{
  for (int i = 0; i < maxLeds; i++)
  {
    ledOrder[i] = random(1,5);
  }
  
}



//Determines which LED should be on based on pot reading.
void ledLogic(int ledNum){

  //Changes leds 1-4 based on ledNum input.
  if (ledNum >=1 && ledNum<=4)
  {
    for (int i = 0; i < 4; i++)
    {
      digitalWrite(ledPins[i], i < ledNum ? HIGH : LOW);

    }
  }

  //Turns all LEDs off
  else if (ledNum == 5)
  {
    for (int i = 0; i < 4; i++)
    {
      digitalWrite(ledPins[i], LOW);
    }
  }


  //Indicates start of guessing stage
  if (ledNum == 6)
  {
    for (int i = 0; i < 4; i++)
    {
      digitalWrite(ledPins[i], LOW);
    }

    for (int i = 0; i < 2; i++)
    {
      for (int j = 0; j < 4; j++)
      {
        digitalWrite(ledPins[j], i == 0 ? HIGH : LOW);
        delay(300);
      }
    }

  }

  //Blinks led on and off. Used when lose
  else if (ledNum == 7)
  {
    bool blinkingBool {true};
    for (int j = 0; j < 8; j ++)
    {
      for (int i = 0; i < 4; i ++)
      {
        digitalWrite(ledPins[i], blinkingBool ? HIGH : LOW);
        
      }
      delay(300);
      blinkingBool = !blinkingBool;

    }
  }

}


//Calculates current position of potentiometer and lights up specific LEDs.
int positionCalc(int potReadingMapped)
{

  if (ledNum <4 && potReadingMapped >= ledNum * 25 + hysteresis)
  {
    ledNum ++;
    levelBeep();
  }

  else if (ledNum >1 && potReadingMapped <= (ledNum -1) * 25 - hysteresis)
  {
    ledNum--;
    levelBeep();
  }
  
  return ledNum;
  
}

//Reads potentiometer and returns value from 0-100.
int potReadingAverage()
{
  int total {};
  int totalMapped;
  //Gets 10 readings and returns average
  for(int i = 0; i<10; i++)
  {
    total += analogRead(potReadingPin);

    totalMapped = {map(total, 0, 4095, 0, 100)};


  }

  return totalMapped / 10;

}

//Starting position of potentiometer.
int startingPos(int potReadingMapped){
  for (int i = 0; i < 4; i++)
  {
    if (potReadingMapped <= 1 + i * 25)
    {
      ledNum = i + 1;
    }
  }

  return ledNum;

}

//Handles tone when changinging ledNum
void levelBeep()
{
  if (millis() - lastBeep >=100)
  {
    tone(speakerPin, 1000 + (ledNum * 1000), 200);
    lastBeep = millis();
  }
}





void setup() {
  pinMode(potPowerPin, OUTPUT);
  pinMode(potReadingPin, INPUT);
  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);
  pinMode(led3Pin, OUTPUT);
  pinMode(led4Pin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  pinMode(speakerPin, OUTPUT);
  Serial.begin(115200);

  //Pot pin must be high constantly so read pin detects change in current.
  digitalWrite(potPowerPin, HIGH);


  ledNum = startingPos(potReadingAverage());

  ledPicker();

  for (int i = 0; i < maxLeds; i++)
  {
    Serial.println(ledOrder[i]);

  }

}






void loop() {
  delay(20);
  int potReading = potReadingAverage();
  int timeBetweenLeds {750};
  int timeBetweenRounds {2000};
  int potReadingMapped {map(potReading, 0, 4095, 0, 100)};
  digitalWrite(potPowerPin, HIGH);
  bool answered = false;
  bool correct = true;
  int userCount = 0;

  for (int i = 0; i < 4; i ++)
  {
    tone(speakerPin, 3000 + (i * 500), 150);
  }

  for (int i = 0; i <= count; i++)
  {
    ledLogic(ledOrder[i]);
    delay(timeBetweenLeds);
    ledLogic(5);
    delay(timeBetweenLeds);
    correctAnswers[i] = ledOrder[i];

  }
  ledLogic(6);

  while (!answered)
  {
    ledLogic(positionCalc(potReadingAverage()));
    //If button press, add current LED position to array
    if (digitalRead(buttonPin) == LOW)
    {
      userAnswers[userCount] = positionCalc(potReadingAverage());
      userCount ++;

      if (userCount == count + 1)
      {
        answered = true;
      }

      //Waits for button to stop being pressed before continuing
      while (digitalRead(buttonPin) == LOW)
      {
        delay(200);

      }
    
    }

  }

  //Comparres user answer to real answer. If something doesnt match, then correct = false
  for(int i = 0; i <= count; i++)
  {
    if (userAnswers[i] != correctAnswers[i])
    {
      correct = false;
    }
  }

  if (correct)
  {
    count ++;
    Serial.println("CORRECT! NEXT ROUND");
    tone(speakerPin, 4000, 200);
    tone(speakerPin, 4500, 200);
  }

  else
  {
    count = 0;
    Serial.println("WRONG. RESETTING");
    ledPicker();
    tone(speakerPin, 1000, 200);
    tone(speakerPin, 700, 200);
    ledLogic(7);
  }

  //Once round ended, turns off all LEDs
  ledLogic(5);
  delay(timeBetweenRounds);


}

