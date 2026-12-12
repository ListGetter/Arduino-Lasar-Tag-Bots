const int irPin = 4;    // IR TRASMIT MORSE CODE TO 2ND BOT
const int dotPin = 2;  // NEW RED LED ON PIN 2 TO PHYSICALLY SEE CODE
const int dashPin = 5; // Pin for the dash (blue light?)
const int buttonPin = 3;  // PUSH BUTTON ON PIN 3 TO PRESS MORSE CODE

// MORSE CODE ALPHABET
const char* morse[] = {
  ".-",    // A
  "-...",  // B
  "-.-.",  // C
  "-..",   // D
  ".",     // E
  "..-.",  // F
  "--.",   // G
  "....",  // H
  "..",    // I
  ".---",  // J
  "-.-",   // K
  ".-..",  // L
  "--",    // M
  "-.",    // N
  "---",   // O
  ".--.",  // P
  "--.-",  // Q
  ".-.",   // R
  "...",   // S
  "-",     // T
  "..-",   // U
  "...-",  // V
  ".--",   // W
  "-..-",  // X
  "-.--",  // Y
  "--.."   // Z
};

void setup() {
  pinMode(irPin, OUTPUT); // Pin 4 IR
  pinMode(dotPin, OUTPUT);  // PIN 2 dot
  pinMode(dashPin, OUTPUT);  // PIN 2 dash
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() == 0) {
    return;  // WAIT FOR SOMEONE TO TYPE TEXT
  }

  char letter = Serial.read();  // READ ONE CHARACTER
  letter = toupper(letter);     // UPPERCASE ONLY

  if (letter == ' ') {
    Serial.print("/ ");
    delay(800);  // PAUSE BETWEEN WORDS TO READ MORSE EASIER
    return;
  }

  if (letter < 'A' || letter > 'Z') {
    return;  // IGNORE NUMBERS AND SPECIAL CHARACTERS
  }

  String pattern = morse[letter - 'A'];  // FIND MORSE CODE IN ALPHABET LIST
  Serial.print(pattern);
  Serial.print(" ");

  for (int i = 0; i < pattern.length(); i++) {

    if (pattern[i] == '.') {
      tone(irPin, 38000); // TURNS ON PIN4 IR 
      digitalWrite(dotPin, HIGH);  // TURNS ON PIN2 LED
      delay(50);
      noTone(irPin);  // Dot: short flash
      delay(450); //additional 450 ms to get a total of 500ms 
      digitalWrite(dotPin, LOW);  // TURNS OFF PIN2 LED
    } else {
      digitalWrite(dashPin, HIGH); //Turns on dash pin, currently set to 5
      for (int q = 0; q < 4; q++){// Dash: 4 fast flashes within 400 ms
        tone(irPin, 38000);
        delay(15);
        noTone(irPin); 
        delay(85);
      }  
      delay(100); //additional 100ms to meet the 500ms quota
      digitalWrite(dashPin, LOW); //Turn off dash pin
    }

    noTone(irPin);// TURN OFF IR Just in case
    delay(100);// PAUSE AFTER EACH BLINK each pulse lasts 600 ms
  }

  delay(1400);  // DELAY BETWEEN LETTERS each letter should be 1400 + 600 = 2000 ms
}
