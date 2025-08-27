const int RED_LED = 2;
const int TURNON_BUTTON = 3;
const long DELAY_DEBOUNCE = 50;

int redLedState = LOW;
long lastTimeDebounce = 0;
int buttonLastState = HIGH;
int buttonState;


void setup() {
  // put your setup code here, to run once:

  Serial.begin(9600);
  
  pinMode(RED_LED, OUTPUT);
  pinMode(TURNON_BUTTON, INPUT_PULLUP);

  digitalWrite(RED_LED, HIGH);
  redLedState = HIGH;
  delay(1000);
  digitalWrite(RED_LED, LOW);
  redLedState = LOW;
}

void loop() {
  // put your main code here, to run repeatedly:
  int buttonCurrentState = digitalRead(TURNON_BUTTON);

  if (buttonCurrentState != buttonLastState) {
      lastTimeDebounce = millis();
  }

  if ((millis() - lastTimeDebounce) > DELAY_DEBOUNCE) {
    // Serial.println(buttonCurrentState);

    if (buttonCurrentState != buttonState) {
      buttonState = buttonCurrentState;

      if (buttonCurrentState == LOW) {

        if (redLedState == LOW) {
          redLedState = HIGH;
        } else {
          redLedState = LOW;
        }
      }
    }
  }

  digitalWrite(RED_LED, redLedState);
  buttonLastState = buttonCurrentState;
}
