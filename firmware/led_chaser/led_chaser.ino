// LED chaser for my STM32 board (Rev 3.4)
// The four LEDs light up one after another. Hold USER to speed it up.
//
// Arduino IDE with STM32duino, board: Generic STM32F1 series -> Generic F103C8Tx

const int ledPin[4] = {PA8, PB15, PB14, PB13};   // LED 1 to 4, left to right
const int buttonPin = PB12;                      // button connects to GND when pressed

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(ledPin[i], OUTPUT);
  }
  pinMode(buttonPin, INPUT_PULLUP);              // reads HIGH until you press it
}

void loop() {
  for (int i = 0; i < 4; i++) {
    // Check the button before every LED, so the speed changes right away
    int wait = 200;
    if (digitalRead(buttonPin) == LOW) {
      wait = 60;
    }

    digitalWrite(ledPin[i], HIGH);
    delay(wait);
    digitalWrite(ledPin[i], LOW);
  }
}
