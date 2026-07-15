#include <FS.h>                   //this needs to be first, or it all crashes and burns...
#include <SPIFFS.h>
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WiFiAP.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <memory>
#include <Wire.h>  
#include <esp_wifi.h>
#include <SPI.h>

#include "SSD1306Wire.h"
#include "SH1106.h"
#include "WIT_Motor_drive.h"
#include "WIT_Servo_lib.h"
#include "WIT_IO.h"
#include "Adafruit_TCS34725.h"
#include "PCF8574.h"

#include "vector"
#define TONE_CHANNEL 1
static const uint8_t KB_BUZZER = 18;
#define BUZZER_PIN 18
#define SOUND_PWM_CHANNEL 0
#define SOUND_RESOLUTION 8
#define SOUND_ON (1 << (SOUND_RESOLUTION - 1))
#define SOUND_OFF 0

PCF8574 botton(0x20);
unsigned long timeElapsed;

SSD1306Wire display(0x3c, 21, 22);
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_1X);
#define _knob 35
#define _button 27
///////// Motor Drive ////////////
/*
#define M1A 25
#define M1B 26
#define M2A 32
#define M2B 33
*/
//#define USB_OUT 23

void wait();
void beep();
int TCS_Read(int C=1);
int WIT_qmc5883_azimuth();
void WIT_cw_to_angle(int target_angle);


class KB_music
{
 public:
  void begin(void);
  void tone(unsigned int frequency, unsigned long duration = 0);
  void noTone();
  void song(std::vector<int> notes,int duration);

 protected:
  uint16_t channel;
  uint16_t bit;

 private:
};



void KB_music::begin(void) {
    //ledcSetup(TONE_CHANNEL, 5000, 13);
}

void KB_music::tone(unsigned int frequency, unsigned long duration)
{
    if (ledcRead(TONE_CHANNEL)) {
        log_e("Tone channel %d is already in use", ledcRead(TONE_CHANNEL));
        return;
    }
    ledcAttachPin(KB_BUZZER, TONE_CHANNEL);
    ledcWriteTone(TONE_CHANNEL, frequency);
    if (duration) {
        delay(duration);
        noTone();
    }
}

void KB_music::noTone()
{
    ledcDetachPin(KB_BUZZER);
    ledcWrite(TONE_CHANNEL, 0);
}

void KB_music::song(std::vector<int>notes,int duration)
{
    for(int freq : notes){
        if(freq == -1){
            noTone();
            delay(duration);
        }else{
            tone(freq,duration);
        }
    }
}

KB_music music = KB_music();

void tone(int pin, int frequency, int duration) {
  ledcSetup(0, frequency, 8);
  ledcAttachPin(pin, 0);
  ledcWrite(0, SOUND_ON);
  delay(duration);
  ledcWrite(0, SOUND_OFF);
}

///////////////////////////setup/////////////////////////
void WIT_ESP32HIT(){

  Serial.begin(115200);
  music.begin();
  // Read sensor for 0-1013 (2^10=1024)
  analogReadResolution(10); 
  
  display.init();
  display.flipScreenVertically();
 
  display.setFont(ArialMT_Plain_16);
  display.drawString(25,0,"LotusDevkit");
  display.drawString(10,20,"Lotus-Arduibot");
  display.drawString(25,40,"Version 1.0");
  display.display();
  delay(1000);
 

  pinMode(_knob , INPUT); //knob
  pinMode(_button , INPUT); // button 
/*
  pinMode(M1A,OUTPUT);
  pinMode(M1B,OUTPUT);
  pinMode(M2A,OUTPUT);
  pinMode(M2B,OUTPUT); 
 */
 /// Motor pin///////
 pinMode(16,OUTPUT);
 pinMode(17,OUTPUT);
// pinMode(4,OUTPUT);
  ledcSetup(4, 5000, 8);
  ledcAttachPin(4, 4);
  
pinMode(2,OUTPUT);
 pinMode(15,OUTPUT);
// pinMode(13,OUTPUT);
  ledcSetup(13, 5000, 8);
  ledcAttachPin(13, 13);
 /*
  ledcSetup(6, 5000, 8);
  ledcSetup(7, 5000, 8);
  ledcSetup(4, 5000, 8);
  ledcSetup(5, 5000, 8); 
  ledcAttachPin(25, 6);
  ledcAttachPin(26, 7);
  ledcAttachPin(32, 4);
  ledcAttachPin(33, 5);
  */
 
  if (tcs.begin()) {
     Serial.println("Found Color sensor");
  }
  /*
  for(int i=0;i<3;i++){
	  botton.digitalWrite(P3, HIGH);
	  botton.digitalWrite(P4, HIGH);
	  botton.digitalWrite(P5, HIGH);
	  botton.digitalWrite(P6, HIGH);
	  botton.digitalWrite(P7, HIGH);
	  delay(200);
	  botton.digitalWrite(P3, LOW);
	  botton.digitalWrite(P4, LOW);
	  botton.digitalWrite(P5, LOW);
	  botton.digitalWrite(P6, LOW);
	  botton.digitalWrite(P7, LOW);
	  delay(200);
  }
  */
  // Splash Screen //
  for (int i = 120; i >= -80; i -= 20) {
    display.clear();
    display.setFont(ArialMT_Plain_24);
    display.drawString(i, 15, String("Start!"));
    display.display();
    delay(100);
  }
  
  display.clear();

  beep();
  beep();
  //wait();
}

void wait(){
  // Press for Green button press //
  display.clear();
  display.setFont(ArialMT_Plain_16);
  display.drawString(20,  0, String("Press!"));
  display.drawString(20, 20, String("Start Button"));
  display.drawString(20, 40, String("to continue."));
  display.display();
  
  int start_Button = 1;
  do{
	start_Button =  digitalRead(_button);
  }while(start_Button);
  // End - Press for Green button press //
}

int TCS_Read(int C=1){
  uint16_t nofilter, red, green, blue;
  //delay(200);
  tcs.getRawData(&red, &green, &blue, &nofilter);
	
  uint32_t sum = nofilter;
  float r, g, b;
  r = red; r /= sum;
  g = green; g /= sum;
  b = blue; b /= sum;
  r *= 256; g *= 256; b *= 256;
  
  //Serial.print("C:\t"); Serial.print(nofilter);
  //Serial.print("\tR:\t"); Serial.print((int)r);
  //Serial.print("\tG:\t"); Serial.print((int)g);
  //Serial.print("\tB:\t"); Serial.print((int)b);
  //Serial.println();
  
  if(C==1) return (int)r;
  else if(C==2) return (int)g;
  else if(C==3) return (int)b;
}


int _Knob(){
  return analogRead(_knob);
}

bool _wit_qmc5883_ready = false;

void WIT_qmc5883_init(){
  if (_wit_qmc5883_ready) return;

  Wire.beginTransmission(0x0D);
  Wire.write(0x0B);
  Wire.write(0x01);
  Wire.endTransmission();

  // Continuous measurement, 200 Hz, 8 gauss, OSR 512.
  Wire.beginTransmission(0x0D);
  Wire.write(0x09);
  Wire.write(0x1D);
  Wire.endTransmission();
  delay(10);
  _wit_qmc5883_ready = true;
}

int WIT_qmc5883_azimuth(){
  WIT_qmc5883_init();

  Wire.beginTransmission(0x0D);
  Wire.write(0x00);
  Wire.endTransmission();
  Wire.requestFrom(0x0D, 6);
  if (Wire.available() < 6) return 0;

  int16_t x = (int16_t)(Wire.read() | (Wire.read() << 8));
  int16_t y = (int16_t)(Wire.read() | (Wire.read() << 8));
  Wire.read();
  Wire.read();

  float heading = atan2((float)y, (float)x) * 180.0f / PI;
  if (heading < 0.0f) heading += 360.0f;
  return (int)heading;
}

void WIT_cw_to_angle(int target_angle){
  int target = target_angle % 360;
  if (target < 0) target += 360;

  int heading = WIT_qmc5883_azimuth();
  while (heading >= 0 && heading <= 180) {
    motor(1, 10);
    motor(2, -10);
    heading = WIT_qmc5883_azimuth();
  }
  ao();
  delay(50);

  heading = WIT_qmc5883_azimuth();
  while (heading >= 180 && heading <= 359) {
    motor(1, 10);
    motor(2, -10);
    heading = WIT_qmc5883_azimuth();
  }
  ao();
  delay(50);

  heading = WIT_qmc5883_azimuth();
  while (heading >= 0 && heading < target) {
    motor(1, 10);
    motor(2, -10);
    heading = WIT_qmc5883_azimuth();
  }
  ao();
}

void beep(){
  int _buzzer = BUZZER_PIN;
  pinMode(_buzzer,OUTPUT);
  digitalWrite(_buzzer,HIGH);
  delay(200);
  digitalWrite(_buzzer,LOW);
}
void beep(int _delay){
  int _buzzer = BUZZER_PIN;
  pinMode(_buzzer,OUTPUT);
  digitalWrite(_buzzer,HIGH);
  delay(_delay);
  digitalWrite(_buzzer,LOW);
}
void beep_on(){
  int _buzzer = BUZZER_PIN;
  pinMode(_buzzer,OUTPUT);
  digitalWrite(_buzzer,HIGH);
}
void beep_off(){
  int _buzzer = BUZZER_PIN;
  pinMode(_buzzer,OUTPUT);
  digitalWrite(_buzzer,LOW);
}
