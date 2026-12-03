
/*
Removed everything from LEDtest that related to the transmitter
*/



void setup()
{
  pinMode(7, INPUT); //Sets 7 to input for IR sensor
  pinMode(2, OUTPUT); // and 2 to output for led light
}

void loop() // Main loop auto-repeats
{
 int irSignal = digitalRead(7);

  if (irSignal == LOW) //IR signal detected
  {
    digitalWrite(2, HIGH);
    delay(100);
  }
  else
  {
    digitalWrite(2, LOW);
  }
  
} 
