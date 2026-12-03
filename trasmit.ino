const int irPin = 4;
const int ledPin = 2;  // NEW: normal LED on pin 2 to see morese code

// Morse code alphabet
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
  pinMode(irPin, OUTPUT);
  pinMode(ledPin, OUTPUT);  // NEW: set up the normal LED
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() == 0) {
    return;  // Wait until someone types something
  }

  char letter = Serial.read();  // Read one character
  letter = toupper(letter);     // Change lowercase to uppercase

  if (letter == ' ') {
    Serial.print("/ ");
    delay(800);  // Extra pause between words
    return;
  }

  if (letter < 'A' || letter > 'Z') {
    return;  // Skip numbers, punctuation, and the Enter key
  }

  String pattern = morse[letter - 'A'];  // Find this letter's Morse code
  Serial.print(pattern);
  Serial.print(" ");

  for (int i = 0; i < pattern.length(); i++) {
    digitalWrite(ledPin, HIGH);  // NEW: turn on the normal LED
    tone(irPin, 38000);          // Turn on the IR signal

    if (pattern[i] == '.') {
      delay(200);  // Dot: short flash
    } else {
      delay(600);  // Dash: long flash
    }

    noTone(irPin);              // Turn off the IR signal
    digitalWrite(ledPin, LOW);  // NEW: turn off the normal LED
    delay(200);                 // Pause after each flash
  }

  delay(400);  // Extra pause between letters
}
