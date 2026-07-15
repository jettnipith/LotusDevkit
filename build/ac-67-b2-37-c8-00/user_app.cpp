#include "WIT_ESP32HIT.h"
/*BASE ON IPST WiFI by INEX & NKP_ONE by PrinceBot*/








void setup()
{
	WIT_ESP32HIT();
    /* setup code */

    /* block setup */
servo(1, 10);
  servo(2, 10);
  servo(3, 10);
  delay(1000);
  servo(1, 80);
  servo(2, 80);
  servo(3, 80);
  delay(1000);
}

void loop()
{
  
  
}
