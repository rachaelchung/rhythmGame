#include <Servo.h>

// Servo
Servo outputServo;
int servoPin = 9;

// Photoresistor
const int sensorPin = A0;


// Photoresistor Readings
int restReading = 110; // measured as full bright - 290 in lab room, 110 in my bedroom
int actionReading = 50; // measured as full cover - 120 in lab room, 50 in my bedroom

int sensorReading = 0;
int sensorLevel = 0;


// LEDs
int led1 = 5;
int led2 = 2;
int led3 = 3;
int led4 = 4;


// Angles
int missAngle = 0;
int goodAngle = 90;
int perfectAngle = 180;

// Trial
int trialCount = 0;

// Time
float hitTimeStart = 0;
float timeToHit = 0;

// Score
int totalScore = 0;


void setup() {
  Serial.begin(9600);
  
  outputServo.attach(servoPin);

  setOutput(0);
  setupSensor();
  setupLED();

  resetGame();
}


void loop() {
  updateSensor();  // Add calls for other sensors as needed.

  // TODO 3: Organize and implement your game logic here. Your program needs to:
  // - Recognize when a player starts a round.
  // - Use sensor input to affect gameplay meaningfully.
  // - Decide when the round ends and how the player did.
  // - Use setOutput(...) or device-specific versions to communicate the result.
  // - Reset for another round by calling resetGame() at the appropriate time.
  // You may create additional game functions to keep this section readable.

  // Remember:
  // - loop() repeats. Use variables to remember progress and prevent repeated
  //   scoring or a new round starting while the previous input is still active.
  // - Preserve the result long enough for the player to recognize it.
  // - Avoid long delays when you need to keep detecting sensor events.
  // - Do not call resetGame() unconditionally on every pass through loop().
  
  while (true) {
    updateSensor();
    gameStartLoop();
    
    if (sensorReading <= actionReading) {
      break;
    }
  }
  
  for (trialCount = 0; trialCount < 5; trialCount++) {
    Serial.println("trial start");
    Serial.println(trialCount);
    
    delay(600);
    trial(trialCount);
  }
  
  gameEnd();
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);
  digitalWrite(led4, LOW);
  delay(2000);
  
  resetGame();
}


// Call once at startup and again when preparing for a new round.
void resetGame() {
  // TODO 4: Clear per-round variables and restore EVERY output to its starting
  // condition. Set any game-progress variables to their initial values.
  // Command 0 is the rest condition in the Milestone 3 starters; adapt this
  // call and add device-specific calls if your game needs different commands.
  setOutput(0);
  trialCount = 0;
  totalScore = 0;

  Serial.println("Ready for a new player.");
}


// ---------- REUSABLE SENSOR AND OUTPUT CODE ----------
// TODO 5: REPLACE the empty functions below with your completed ones.
// Do not paste a second copy of a function with the same name. If you're 
// using more than one sensor/output, use descriptive function names

void setupSensor() {
  pinMode(sensorPin, INPUT);
}

void updateSensor()
{
  sensorReading = analogRead(sensorPin);
  sensorLevel = map(sensorReading, restReading, actionReading, 0, 100);

  // readings between 0 and 100.
  sensorLevel = constrain(sensorLevel, 0, 100);
}

void setOutput(int outputCommand) {
  outputCommand = constrain(outputCommand, 0, 100);

  // convert from 0-100 to an angle from restAngle to actionAngle.
  int servoAngle = map(outputCommand, 0, 100, 0, 180);

  outputServo.write(servoAngle);
}

void setupLED() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
}


// GAME FUNCTIONS

// blinking while waiting to start
void gameStartLoop() {
  digitalWrite(led1, HIGH);
  digitalWrite(led2, HIGH);
  digitalWrite(led3, HIGH);
  digitalWrite(led4, HIGH);
  
  delay(1000);
  
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);
  digitalWrite(led4, LOW);
  
  delay(1000);
}


// showing final score animation
void gameEnd() {
  int percentCorrect = ( (totalScore*100) / 15 );
  Serial.println(percentCorrect);
  
  delay(2000);
  digitalWrite(led1, HIGH);
  delay(2000);
  if (percentCorrect >= 35) { // all misses threshold
    digitalWrite(led2, HIGH);
    delay(2000);
  }
  if (percentCorrect >= 66) { 
    digitalWrite(led3, HIGH);
    delay(2000);
  }
  if (percentCorrect >= 98) { // all perfect threshold
    digitalWrite(led4, HIGH);
    delay(2000);
  }
                          
  setOutput(percentCorrect);
}

// rhythm trials --> 600ms ~ 100bpm
// thus 600 --> quarter note
// 900 --> dotted quarter note
// 300 --> eighth note
// in four/four time, so each row should add up to 2400
// sorry I got lazy with the variables lol hopefully numbers are finee
int rhythms[5][4] = {
  {600, 600, 600, 600},
  {900, 300, 900, 300},
  {900, 300, 300, 900},
  {300, 900, 300, 900},
  {600, 600, 300, 900}
};

void trial(int count) {
  float beatOne = rhythms[count][0];
  float beatTwo = rhythms[count][1];
  float beatThree = rhythms[count][2];
  float beatFour = rhythms[count][3];
  
  // this looks monstrous, but I swear it's just a loop of the flashing LEDs
  digitalWrite(led1, HIGH);
  delay(beatOne);
  digitalWrite(led1, LOW);
  digitalWrite(led2, HIGH);
  delay(beatTwo);
  digitalWrite(led2, LOW);
  digitalWrite(led3, HIGH);
  delay(beatThree);
  digitalWrite(led3, LOW);
  digitalWrite(led4, HIGH);
  delay(beatFour);
  digitalWrite(led4, LOW);
  digitalWrite(led1, HIGH);
  delay(beatOne);
  digitalWrite(led1, LOW);
  digitalWrite(led2, HIGH);
  delay(beatTwo);
  digitalWrite(led2, LOW);
  digitalWrite(led3, HIGH);
  
  // time starts right after the 3rd LED so that you can be either early or late
  hitTimeStart = millis(); 
  bool led3On = true;
  
  while (true) {
    float timeElapsed = millis() - hitTimeStart;
    
    // just a check so that the sensor is sensing while the 3rd led turns off in time
    if (led3On && timeElapsed >= beatThree) {
      digitalWrite(led3, LOW);
      led3On = false;
    }
    
    updateSensor();
      
    if (sensorReading <= actionReading) {
      Serial.println(timeElapsed);
      timeToHit = abs(beatThree - timeElapsed);
      Serial.println(timeToHit);
      digitalWrite(led3, LOW);
      scoreIndicator(timeToHit);
      
      break;
    }
  }
  
}


// SERVO OUTPUT

void scoreIndicator(float time) {
  // add to totalScore, 1 for poor, 2 for good, 3 for perfect
  if (time <= 60) {
    Serial.println("perf");
    totalScore += 3;
    setOutput(100);
  } else if (time <= 130) {
    Serial.println("good");
    totalScore += 2;
    setOutput(50);
  } else {
    Serial.println("miss");
    totalScore += 1;
    setOutput(0);
  }
  Serial.println(totalScore);
}