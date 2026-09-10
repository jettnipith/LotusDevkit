#include "WIT_ESP32HIT.h"
/*BASE ON IPST WiFI by INEX & NKP_ONE by PrinceBot*/




Number knob_val;



void setup()
{
	WIT_ESP32HIT();
    /* setup code */

    /* block setup */
pinMode(25,INPUT);
  pinMode(26,INPUT);
}

void loop()
{
    display.clear();
  knob_val = (_Knob());
  knob_val = map(knob_val, 0, 1023, 0, 100);
  display.setFont(ArialMT_Plain_10);
  display.drawString(0,0,String(String("L:")));
  display.setFont(ArialMT_Plain_10);
  display.drawString(50,0,String(digitalRead(26)));
  display.setFont(ArialMT_Plain_10);
  display.drawString(0,10,String(String("R:")));
  display.setFont(ArialMT_Plain_10);
  display.drawString(50,10,String(digitalRead(25)));
  display.setFont(ArialMT_Plain_10);
  display.drawString(0,20,String(String("Speed:")));
  display.setFont(ArialMT_Plain_10);
  display.drawString(50,20,String(knob_val));
  if ((digitalRead(26) == 0) && (digitalRead(25) == 0)) {
    display.setFont(ArialMT_Plain_24);
    display.drawString(0,30,String(String("Go")));
    motor(1,  knob_val);	motor(2,  knob_val);
  } else if ((digitalRead(26) == 1) && (digitalRead(25) == 0)) {
    display.setFont(ArialMT_Plain_24);
    display.drawString(0,30,String(String("Left")));
    motor(1,  (-50));	motor(2,  50);
    delay(100);
  } else if ((digitalRead(26) == 0) && (digitalRead(25) == 1)) {
    display.setFont(ArialMT_Plain_24);
    display.drawString(0,30,String(String("Right")));
    motor(1,  50);	motor(2,  (-50));
    delay(100);
  } else {
    display.setFont(ArialMT_Plain_24);
    display.drawString(0,30,String(String("Stop")));
    motor(1,  0);	motor(2,  0);
  }
  display.display();

  
}
