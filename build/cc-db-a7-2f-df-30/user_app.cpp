#include "WIT_ESP32HIT.h"
/*BASE ON IPST WiFI by INEX & NKP_ONE by PrinceBot*/








void setup()
{
	WIT_ESP32HIT();
    /* setup code */

    /* block setup */

}

void loop()
{
    display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0,0,String(analogRead(26)));
  display.setFont(ArialMT_Plain_10);
  display.drawString(30,0,String(analogRead(25)));
  display.display();
  motor(1,  50);	motor(2,  50);

  
}
