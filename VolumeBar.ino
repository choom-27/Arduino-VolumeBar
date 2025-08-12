#include <LiquidCrystal.h>
LiquidCrystal lcd(12,11,6,5,4,3);

const int pm = A0;
int volume;
int pmVal;
int prevBars = -1;
int bars; 
int muteState;
int prevMuteState = 0;
const int mute = 9;
bool muted = false;




void setup() {

  Serial.begin (9600);
  lcd.begin(16,2);
  lcd.print("VOLUME");
  lcd.setCursor(0,1);
  pinMode(mute, INPUT_PULLUP);

}

void loop() {

  //Flip Flop
 
   muteState = digitalRead(mute);

   if (muteState == 0 && prevMuteState == 1)
   {
    muted = !muted;
   }
   prevMuteState = muteState;

    //Divides the analog value by 64 to obtain 16 possible bars 

    pmVal = analogRead(pm);
    bars = pmVal / 64;;

    //Overwrites line
    
    lcd.setCursor(0,1);

    //Prints how many bars there are rapidly

    if (!muted)
    {
      for (int i = 0; i < bars; i++)
      {

        lcd.print("|");
      } 

      //Accounts for decreasing volume 

      for (int i = bars; i < prevBars; i++)
      {
        lcd.print(" ");
      } 

      prevBars = bars; 

      //Maps volume to pot sensor

      volume = map(pmVal, 0, 1023, 0, 1000);

      lcd.setCursor(0,0);
      lcd.print("VOLUME:");
      tone(8,volume);

      //Delay
      
      delay(100);
    }
    else 
    {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("MUTED");
      tone(8,0);
      delay(100);
    }

}
