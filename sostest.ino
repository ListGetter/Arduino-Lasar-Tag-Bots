void setup() {
  pinMode(4, OUTPUT); // IR LASER 
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {  // Did someone type something?
    char letter = Serial.read(); // Read one character

    if (letter == 'S') {
      dot();
      dot();
      dot();
      delay(200); // Two extra dot lengths before the next letter
    }

    if (letter == 'O') {
      dash();
      dash();
      dash();
      delay(200);
    }
}

void dot() {
  tone(4, 38000);  // Turn on the IR signal
  delay(100);      // A dot lasts 100 milliseconds
  noTone(4);       // Turn off the IR signal
  delay(100);      // Pause after the dot
}

void dash() {
  tone(4, 38000);
  delay(300);      // A dash lasts three times as long as a dot
  noTone(4);
  delay(100);      // Pause after the dash
}
