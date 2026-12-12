
unsigned long pulsestarttime = 0
int pulsecount = 0
void setup()
{
  pinMode(7, INPUT); //Sets 7 to input for IR sensor
  pinMode(2, OUTPUT); // and 2 to output for led light
}

void loop() // Main loop auto-repeats
{
  unsigned long currenttime = millis()
 int irSignal = digitalRead(7);

  if (irSignal == LOW) //IR signal detected
  {
    if (currenttime - pulsestarttime > 550){ //If it just detected a signal 550ms after the first pulse of the signal.
      pulsestarttime = currenttime //its a new signal since each signal's pulses should end 500ms after the first one even for a dash
    } 
    digitalWrite(2, HIGH);
    delay(100);
  }
  else
  {
    digitalWrite(2, LOW);
  }
  
} 
