#include "WIT_ESP32HIT.h"
/*BASE ON IPST WiFI by INEX & NKP_ONE by PrinceBot*/

#include "LotusBLENotify.h"


boolean is_sensor_on_black(int analog_input, int splitter_input);
int analog_input;
int splitter_input;
Number counter;
Boolean fv_logic;
Number spliter_l;
Number spliter_r;
Number knob_val;
int is_l_on_black;
int is_r_on_black;

boolean is_sensor_on_black(int analog_input, int splitter_input){
          fv_logic = false;
  if (analog_input > splitter_input) {
    fv_logic = true;
  }

          return fv_logic;

}

void setup()
{
	WIT_ESP32HIT();
    /* setup code */

    /* block setup */
pinMode(25,INPUT);
  pinMode(26,INPUT);
  spliter_l = 200;
  spliter_r = 200;
  counter = 200;
  
  LotusBLENotify::begin(String(String("LotusDevkit")));
  while (!
  LotusBLENotify::isConnected()) {
    display.clear();

    display.setFont(ArialMT_Plain_10);
    display.drawString(0,0,String(String("Waiting for connection")));
    display.display();
  }
}

void loop()
{
  /**
 * Describe this function...
 */
  counter = counter + 1;
  LotusBLENotify::notify(String(String(static_cast<long>(counter))));
  display.clear();
  knob_val = (_Knob());
  knob_val = map(knob_val, 0, 1023, 0, 100);
  display.setFont(ArialMT_Plain_10);
  display.drawString(0,0,String(String("L:")));
  display.setFont(ArialMT_Plain_10);
  display.drawString(50,0,String(analogRead(26)));
  display.setFont(ArialMT_Plain_10);
  display.drawString(0,10,String(String("R:")));
  display.setFont(ArialMT_Plain_10);
  display.drawString(50,10,String(analogRead(25)));
  display.setFont(ArialMT_Plain_10);
  display.drawString(0,20,String(String("Speed:")));
  display.setFont(ArialMT_Plain_10);
  display.drawString(50,20,String(knob_val));
  is_l_on_black = is_sensor_on_black(analogRead(26), spliter_l);
  is_r_on_black = is_sensor_on_black(analogRead(25), spliter_r);
  if ((is_l_on_black == 0) && (is_r_on_black == 0)) {
    display.setFont(ArialMT_Plain_24);
    display.drawString(0,30,String(String("Go")));
    motor(1,  knob_val);	motor(2,  knob_val);
  } else if ((is_l_on_black == 1) && (is_r_on_black == 0)) {
    display.setFont(ArialMT_Plain_24);
    display.drawString(0,30,String(String("Left")));
    motor(1,  (-50));	motor(2,  50);
    delay(100);
  } else if ((is_l_on_black == 0) && (is_r_on_black == 1)) {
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
