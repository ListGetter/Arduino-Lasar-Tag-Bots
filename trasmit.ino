const int irPin = 4;    // IR TRASMIT MORSE CODE TO 2ND BOT
const int ledPin = 2;  // NEW RED LED ON PIN 2 TO PHYSICALLY SEE CODE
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
  pinMode(ledPin, OUTPUT);  // PIN 2 RED LED
  pinMode(buttonPin, INPUT); // Butotn pin
  Serial.begin(9600);
}

void loop() {
 if (digitalRead(buttonPin) == HIGH) {
   digitalWrite(ledPin, HIGH);  // BUTTON REDLED
   tone(irPin, 38000);          // IRLASER TURN ON
   while (digitalRead(buttonPin) == HIGH) { // BUTTON HELD DOWN
       delay(1);                  // DELAY 1 MILLISECOND
   }                              // BUTTON RELEASE 
    noTone(irPin);               // STOP IR LASER 
   digitalWrite(ledPin, LOW);   // RED LED OFF
    return;
 }                                // END OF BUTTON SECTION
  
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
    digitalWrite(ledPin, HIGH);  // TURNS ON PIN2 LED
    tone(irPin, 38000);          // TURNS ON PIN4 IR 

    if (pattern[i] == '.') {
      delay(200);  // Dot: short flash
    } else {
      delay(600);  // Dash: long flash
    }

    noTone(irPin);              // TURN OFFIR IR
    digitalWrite(ledPin, LOW);  // TURN OFF LED
    delay(200);                 // PAUSE AFTER EACH BLINK
  }

  delay(400);  // DELAY BETWEEN LETTERS
}
