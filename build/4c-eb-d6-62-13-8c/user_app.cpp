#include "WIT_ESP32HIT.h"
/*BASE ON IPST WiFI by INEX & NKP_ONE by PrinceBot*/




void P();
void L0();
void R0();
void track();
void L1();
void R1();
void L2();
void L();
void R2();
void R();
void Analog();
void L3();
void R3();
Number s0;
Number AA0;
Number knob;
Number s1;
Number s2;
Number s3;
Number AA1;
Number button;
Number AA2;
Number AA3;

void P(){
          while (true) {
    track();
    if (((s0 < AA0) && (s1 < AA1)) || (((s1 < AA1) && (s2 < AA2)) || ((s2 < AA2) && (s3 < AA3)))) {
      motor(1,  40);	motor(2,  40);
       tone(BUZZER_PIN, 262, 50); delay(150);
      ao();
      delay(100);
      break;
    }
  }

          return;

}
void L0(){
          while (true) {
    s0 = analogRead(26);
    motor(1,  (-40));	motor(2,  40);
    if (s0 < AA0) {
       tone(BUZZER_PIN, 262, 50); ao();
      delay(100);
      break;
    }
  }

          return;

}
void R0(){
          while (true) {
    s0 = analogRead(26);
    motor(1,  40);	motor(2,  (-40));
    if (s0 < AA0) {
       tone(BUZZER_PIN, 262, 50); ao();
      delay(100);
      break;
    }
  }

          return;

}
void track(){
          s0 = analogRead(26);
  s1 = analogRead(25);
  s2 = analogRead(14);
  s3 = analogRead(12);
  if (s1 < AA1) {
    motor(1,  0);	motor(2,  40);
    delay(5);
  } else if (s2 < AA2) {
    motor(1,  40);	motor(2,  0);
    delay(5);
  } else {
    motor(1,  40);	motor(2,  40);
    delay(5);
  }

          return;

}
void L1(){
          while (true) {
    s1 = analogRead(25);
    motor(1,  (-40));	motor(2,  40);
    if (s1 < AA1) {
       tone(BUZZER_PIN, 262, 50); ao();
      delay(100);
      break;
    }
  }

          return;

}
void R1(){
          while (true) {
    s1 = analogRead(25);
    motor(1,  40);	motor(2,  (-40));
    if (s1 < AA1) {
       tone(BUZZER_PIN, 262, 50); ao();
      delay(100);
      break;
    }
  }

          return;

}
void L2(){
          while (true) {
    s2 = analogRead(14);
    motor(1,  (-40));	motor(2,  40);
    if (s2 < AA2) {
       tone(BUZZER_PIN, 262, 50); ao();
      delay(100);
      break;
    }
  }

          return;

}
void L(){
          L0();
  L1();

          return;

}
void R2(){
          while (true) {
    s2 = analogRead(14);
    motor(1,  40);	motor(2,  (-40));
    if (s2 < AA2) {
       tone(BUZZER_PIN, 262, 50); ao();
      delay(100);
      break;
    }
  }

          return;

}
void R(){
          R3();
  R2();

          return;

}
void Analog(){
          while(1) {
    s0 = analogRead(26);
    s1 = analogRead(25);
    s2 = analogRead(14);
    s3 = analogRead(12);
    display.clear();

    display.setFont(ArialMT_Plain_16);
    display.drawString(0,0,String(String("S0 =")));

    display.setFont(ArialMT_Plain_16);
    display.drawString(0,15,String(String("S 1=")));

    display.setFont(ArialMT_Plain_16);
    display.drawString(0,30,String(String("S2 =")));

    display.setFont(ArialMT_Plain_16);
    display.drawString(0,45,String(String("S3 =")));

    display.setFont(ArialMT_Plain_16);
    display.drawString(50,0,String(s0));

    display.setFont(ArialMT_Plain_16);
    display.drawString(50,15,String(s1));

    display.setFont(ArialMT_Plain_16);
    display.drawString(50,30,String(s2));

    display.setFont(ArialMT_Plain_16);
    display.drawString(50,45,String(s3));
    display.display();
    delay(50);
  }

          return;

}
void L3(){
          while (true) {
    s3 = analogRead(12);
    motor(1,  (-40));	motor(2,  40);
    if (s3 < AA3) {
       tone(BUZZER_PIN, 262, 50); ao();
      delay(100);
      break;
    }
  }

          return;

}
void R3(){
          while (true) {
    s3 = analogRead(12);
    motor(1,  40);	motor(2,  (-40));
    if (s3 < AA3) {
       tone(BUZZER_PIN, 262, 50); ao();
      delay(100);
      break;
    }
  }

          return;

}

void setup()
{
	WIT_ESP32HIT();
    /* setup code */

    /* block setup */
pinMode(27,INPUT);
  AA0 = 100;
  AA1 = 100;
  AA2 = 100;
  AA3 = 100;
}

void loop()
{
  /**
 * Describe this function...
 */
/**
 * Describe this function...
 */
/**
 * Describe this function...
 */
/**
 * Describe this function...
 */
/**
 * Describe this function...
 */
/**
 * Describe this function...
 */
/**
 * Describe this function...
 */
/**
 * Describe this function...
 */
/**
 * Describe this function...
 */
/**
 * Describe this function...
 */
/**
 * Describe this function...
 */
/**
 * Describe this function...
 */
/**
 * Describe this function...
 */
  display.clear();
  knob = (_Knob()) / (1023 / 10);
  button = digitalRead(27);
  display.setFont(ArialMT_Plain_24);
  display.drawString(0,0,String(knob));
  display.display();
  if ((knob == 0) && (button == 0)) {
    Analog();
  }
  if ((knob == 1) && (button == 0)) {
    track();
  }
  if ((knob == 2) && (button == 0)) {
    P();
  }
  if ((knob == 3) && (button == 0)) {
    L();
  }
  if ((knob == 4) && (button == 0)) {
    R();
  }
  if ((knob == 5) && (button == 0)) {
    P();
    P();
    P();
    R();
    P();
    P();
    L();
    P();
    P();
  }
  if ((knob == 6) && (button == 0)) {
  }
  if ((knob == 7) && (button == 0)) {
  }
  if ((knob == 8) && (button == 0)) {
  }
  if ((knob == 9) && (button == 0)) {
  }
  if ((knob == 10) && (button == 0)) {
  }

  
}
