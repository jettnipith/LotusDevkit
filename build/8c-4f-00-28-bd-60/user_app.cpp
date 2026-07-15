#include "WIT_ESP32HIT.h"
/*BASE ON IPST WiFI by INEX & NKP_ONE by PrinceBot*/








void setup()
{
	WIT_ESP32HIT();
    /* setup code */

    /* block setup */
pinMode(15,OUTPUT);
  pinMode(2,OUTPUT);
  pinMode(19,OUTPUT);
  pinMode(18,OUTPUT);
}

void loop()
{
    digitalWrite(15,1);
  digitalWrite(2,0);
  digitalWrite(19,1);
  digitalWrite(18,0);
  delay(1000);
  digitalWrite(15,0);
  digitalWrite(2,1);
  digitalWrite(19,0);
  digitalWrite(18,1);
  delay(500);

  
}
