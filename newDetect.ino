/*
pulse refers to any ir signal
signal is made up of one pulse for a dot or 4 pulses in quick succession if its a dash
letter is made up of multiple signals to make a letter, such as ... for S or --- for O
*/
unsigned long lastsignalcomplete = 100000;
unsigned long currenttime = 0;
unsigned long pulsestarttime = 100000;
int pulsecount = 0;
unsigned long deltat = 0;
string letter = "";
string signalval = "";
void setup()
{
  pinMode(7, INPUT); //Sets 7 to input for IR sensor
  pinMode(2, OUTPUT); // and 2 to output for led light
}

void loop() // Main loop auto-repeats
{
  currenttime = millis();
  deltat = currenttime - pulsestarttime; //time since pulse started
  int irSignal = digitalRead(7);

  if (deltat > 1200 && letter != "") { //If the letter is populated with signals and its been over 1200 ms, reset the letter and print out the letter.
    
    
    
    pulsecount = 0;
    letter = ""
  }
  else if (deltat > 550){ //If 550ms after the first pulse of the signal.
    
    if (pulsecount >= 3){// if 3 pulses within 500ms, its a dash
      signal += "-";
    }
    else if (pulsecount > 0){// if its 1 or 2 pulses in total, count as a dot.
      signal += ".";
    } //if no pulses then its nothing
    pulsecount = 0;
    }

  


  if (irSignal == LOW && deltat > 30) //IR signal detected
  {
    if (deltat > 550){ // if its been 550 ms since the last one then it must be a new letter
      pulsestarttime = currenttime; //its a new signal since each signal's pulses should end 500ms after the first one even for a dash
    }
    digitalWrite(2, HIGH);
    pulsecount ++;
    delay(20); //maybe necessary to not detect the same thing over and over, must be below 50 to detect dashes since pulses of a dash come 4 times every 50 ms
      // delay wont interfere with millis command
  }
  else
  {
    digitalWrite(2, LOW);
  }
  
} 
