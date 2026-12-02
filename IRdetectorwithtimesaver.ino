
/*
This turns on a LED light when the beam of IR light crosses the IR detector and saves the time since the last detection in a string in order to decode something later
*/

String pauses = "";
unsigned long totaltime = millis();
unsigned long lasthittime = millis();
unsigned long hittimedifference;

void setup()
{
  pinMode(4, OUTPUT); // for the IR light
  tone(4, 38000);//Loops the 38000 forever
  pinMode(7, INPUT); //Sets 7 to input for IR sensor
  pinMode(2, OUTPUT); // and 2 to output for led light

  Serial.begin(9600);


}

void loop() // Main loop auto-repeats
{
 int irSignal = digitalRead(7);

  if (irSignal == LOW) //IR signal detected
  {
    hittimedifference = millis() - lasthittime;
    lasthittime = millis();
    
    
    pauses += hittimedifference;
    pauses += ",";
    Serial.println(pauses);


    digitalWrite(2, HIGH);
    //noTone(4); //Turns off the IR for .1 seconds to reset the IR detector
    delay(100);
    tone(4, 38000); //Starts playing tone forever again
  }
  else
  {
    digitalWrite(2, LOW);
  }
  
} 
