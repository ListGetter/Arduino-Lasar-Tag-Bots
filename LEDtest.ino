
/*
This turns on a LED light when the beam of IR light crosses the IR detector or if the light bounces off your hand or something into the detector.

4 hours. I couldn't get the sensor to detect the IR LED using a basic test circuit, the professor informed me that it turns out I needed to send
the IR light with a certain frequency. Looking at the BOE shield documentation which uses the same IR transmitter and receiver pair
as paralax, I found out 38000 was a good frequency to send IR light bursts. After a while, I got the code to work using some chat GPT and the source code from
page 223 of Robotics with the BOE Shield-Bot for Arduino, v1.1 (#122-32335). 

I noticed that the light would only turn on then immediately turn off. It acted as a pulse.
I wanted the light to be on constantly as it has a signal so I had the light turn off for .1 seconds when it detects the beam so it
repulses every .1 seconds making the light stay on.
*/



void setup()
{
  pinMode(4, OUTPUT); // for the IR light
  tone(4, 38000);//Loops the 38000 forever
  pinMode(7, INPUT); //Sets 7 to input for IR sensor
  pinMode(2, OUTPUT); // and 2 to output for led light
}

void loop() // Main loop auto-repeats
{
 int irSignal = digitalRead(7);

  if (irSignal == LOW) //IR signal detected
  {
    digitalWrite(2, HIGH);
    noTone(4); //Turns off the IR for .1 seconds to reset the IR detector
    delay(100);
    tone(4, 38000); //Starts playing tone forever again
  }
  else
  {
    digitalWrite(2, LOW);
  }
  
} 
