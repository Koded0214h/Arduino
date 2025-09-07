// Reaction Timer Game

int ledPin = 6;
int buttonPin = 7;
int buzzerPin = 5;

bool waitingForReaction = false;
unsigned long startTime;
unsigned long reactionTime;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // internal pull-up
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);
  Serial.println("Reaction Timer Ready!");
}

void loop() {
  if (!waitingForReaction) {
    delay(random(2000, 5000));  // wait 2–5 seconds randomly

    digitalWrite(ledPin, HIGH); // LED ON → signal start
    tone(buzzerPin, 1000, 200); // short beep

    startTime = millis();
    waitingForReaction = true;
  }

  // Wait for button press
  if (waitingForReaction && digitalRead(buttonPin) == LOW) {
    reactionTime = millis() - startTime;

    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);

    Serial.print("Reaction Time: ");
    Serial.print(reactionTime);
    Serial.println(" ms");

    // feedback sound
    tone(buzzerPin, 500, 300);
    delay(1000); // pause before next round

    waitingForReaction = false;
  }
}
