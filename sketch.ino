#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initializing pins

#define redBPin 1
#define yellowBPin 2
#define blueBPin 3
#define greenBPin 4
#define powerBPin 5

#define buzzerPin 13
#define redLedPin 12
#define greenLedPin 11
#define blueLedPin 10

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Initializing button functionality

int redButtonPressed;
int yellowButtonPressed;
int blueButtonPressed;
int greenButtonPressed;
int powerButtonPressed;


int prevRedButton = LOW;
int prevYellowButton = LOW;
int prevBlueButton = LOW;
int prevGreenButton = LOW;
int prevPowerButton = LOW;

// Button debounce time

unsigned long time = 0;
unsigned long debounce = 200UL;

// Morse code delay time

int shortTime = 300;
int longTime = 900;

// System On/Off state

bool systemOn = true;

// Morse code for letters

char* letters[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", // A-I
    ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", // J-R 
    "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.." // S-Z
};

// Letter and morse code pairing

class morseCode {
    public:
        char l;
        char* m;
        morseCode( char letter, char* morse) {
            l = letter;
            m = morse;
        }
};

// Display function

void displayLetter(char letter1){
  morseCode code1(letter1, letters[letter1 - 'A']);

    lcd.clear();
    lcd.print(code1.l);
    flashSequence(code1.m);
}

// System Setup

void setup() {

    // Setting pin modes

    pinMode (redBPin, INPUT_PULLUP);
    pinMode (yellowBPin, INPUT_PULLUP);
    pinMode (blueBPin, INPUT_PULLUP);
    pinMode (greenBPin, INPUT_PULLUP);
    pinMode (powerBPin, INPUT_PULLUP);
  

    pinMode (redLedPin, OUTPUT);
    pinMode (blueLedPin, OUTPUT);
    pinMode (greenLedPin, OUTPUT);
    pinMode (buzzerPin, OUTPUT);


    // Data transmission rate

    Serial.begin(9600);

    // LCD Setup

    lcd.init();
    lcd.backlight();
    lcd.clear();

    // Initializing system state

    updateSystemState();

}

void loop() {

    // Initializing button reading

    redButtonPressed = digitalRead(redBPin);
    yellowButtonPressed = digitalRead(yellowBPin);
    blueButtonPressed = digitalRead(blueBPin);
    greenButtonPressed = digitalRead(greenBPin);
    powerButtonPressed = digitalRead(powerBPin);

    // On/Off button functionality

     if(powerButtonPressed == HIGH && prevPowerButton == LOW && millis() - time > debounce){
        if (systemOn == true) {
            systemOn = false;
            updateSystemState();
        } else {
            systemOn = true;
            updateSystemState();
        }

        time = millis();
    }
    prevPowerButton = powerButtonPressed;

    // Case 1

    if(greenButtonPressed == HIGH && prevGreenButton == LOW && millis() - time > debounce){
        if (systemOn){

            tone(buzzerPin, 70, 100);
            displayLetter('U');
            displayLetter('P');
            displayLetter('T');
            delay(longTime);
            updateSystemState();
        }
    }
    prevGreenButton = greenButtonPressed;

    // Case 2

    if(blueButtonPressed == HIGH && prevBlueButton == LOW && millis() - time > debounce){
        if (systemOn){

            tone(buzzerPin, 60, 100);
            displayLetter('A');
            displayLetter('C');
            delay(longTime);
            updateSystemState();
        }
    }
    prevBlueButton = blueButtonPressed;

    // Case 3

    if(yellowButtonPressed == HIGH && prevYellowButton == LOW && millis() - time > debounce){
        if (systemOn){

            tone(buzzerPin, 50, 100);
            displayLetter('I');
            displayLetter('N');
            displayLetter('F');
            displayLetter('O');
            displayLetter('R');
            displayLetter('M');
            displayLetter('A');
            displayLetter('T');
            displayLetter('I');
            displayLetter('C');
            displayLetter('A');
            delay(longTime);
            updateSystemState();
        }
    }
    prevYellowButton = yellowButtonPressed;

    // Case 4

    if(redButtonPressed == HIGH && prevRedButton == LOW && millis() - time > debounce){
        if (systemOn){

            tone(buzzerPin, 40, 100);
            displayLetter('S');
            displayLetter('I');
            displayLetter('S');
            displayLetter('T');
            displayLetter('E');
            displayLetter('M');
            displayLetter('E');
            lcd.clear();
            delay(longTime);
            displayLetter('I');
            displayLetter('N');
            displayLetter('C');
            displayLetter('O');
            displayLetter('R');
            displayLetter('P');
            displayLetter('O');
            displayLetter('R');
            displayLetter('A');
            displayLetter('T');
            displayLetter('E');
            delay(longTime);
            updateSystemState();
        }
    }
    prevRedButton = redButtonPressed;

}

// System state function

void updateSystemState() {
    if (systemOn) {
        // clear LEDs
        digitalWrite(redLedPin, LOW);
        digitalWrite(greenLedPin, LOW);

        // Power ON LED
        digitalWrite(greenLedPin, HIGH);
        lcd.clear();
        lcd.print("ON");
    } else {
        // clear LEDs
        digitalWrite(redLedPin, LOW);
        digitalWrite(greenLedPin, LOW);

        // Power OFF LED
        digitalWrite(redLedPin, HIGH);
        lcd.clear();
        lcd.print("OFF");
    }
}

// Display code function

void flashSequence(char* sequence) {
    int i = 0;
    while(sequence[i] != NULL) {
        flashShortOrLong(sequence[i]);
        i++;
    }
    delay(longTime);
}

// Function to display either short or long unit

void flashShortOrLong(char shortOrLong) {
    digitalWrite(blueLedPin, HIGH);
    if (shortOrLong == '.') {
        delay(shortTime);
    } else {
        delay(longTime);
    }
    digitalWrite(blueLedPin, LOW);
    delay(shortTime); 
}

