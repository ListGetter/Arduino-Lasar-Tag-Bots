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
  tone(4, 38000);                // Start sending IR
  delay(200);                    // Keep sending for 200 milliseconds
  noTone(4);                     // Stop sending IR
}

void dash() {
  tone(4, 38000);
  delay(600);                    // A dash lasts three times as long
  noTone(4);
}
