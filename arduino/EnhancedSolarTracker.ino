#include <Wire.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_INA219.h>

// UNO: LDRs A0-A3, pan D9, tilt D10, I2C A4/A5.
// Install Adafruit INA219 and LiquidCrystal_I2C libraries.
const byte LDR[4]={A0,A1,A2,A3};
const bool BRIGHTER_HIGH=true;
const int DEAD_BAND=40, STEP_SIZE=2, MIN_ANGLE=10, MAX_ANGLE=170;
const int LOW_LIGHT=80, SAMPLE_COUNT=5;
const unsigned long INTERVAL=500;
const int PAN_DIR=1, TILT_DIR=1; // Set either to -1 if movement is reversed.
Servo pan,tilt;
LiquidCrystal_I2C lcd(0x27,16,2);
Adafruit_INA219 panel(0x40), battery(0x41);
int panPos=90,tiltPos=90;
bool panelOK=false,batteryOK=false;
unsigned long previous=0,energyTime=0;
double energyWh=0;

int readLdr(byte pin){long n=0;for(int i=0;i<SAMPLE_COUNT;i++){n+=analogRead(pin);delay(3);}int v=n/SAMPLE_COUNT;return BRIGHTER_HIGH?v:1023-v;}
void moveAxis(int dp,int dt){
 panPos=constrain(panPos+dp,MIN_ANGLE,MAX_ANGLE);
 tiltPos=constrain(tiltPos+dt,MIN_ANGLE,MAX_ANGLE);
 pan.write(panPos);tilt.write(tiltPos);
}
void setup(){
 Serial.begin(9600);Wire.begin();
 pan.attach(9);tilt.attach(10);pan.write(panPos);tilt.write(tiltPos);
 lcd.init();lcd.backlight();lcd.print("Solar Tracker");
 panelOK=panel.begin();batteryOK=battery.begin();
 if(panelOK)panel.setCalibration_32V_2A();
 if(batteryOK)battery.setCalibration_32V_2A();
 delay(1000);lcd.clear();energyTime=millis();
}
void loop(){
 if(millis()-previous<INTERVAL)return;previous=millis();
 int tl=readLdr(LDR[0]),tr=readLdr(LDR[1]),bl=readLdr(LDR[2]),br=readLdr(LDR[3]);
 int light=(tl+tr+bl+br)/4;
 const char* state="TRACKING";
 if(light<LOW_LIGHT)state="LOW LIGHT";
 else{
  int horizontal=((tl+bl)-(tr+br))/2;
  int vertical=((tl+tr)-(bl+br))/2;
  if(abs(horizontal)>DEAD_BAND)moveAxis((horizontal>0?STEP_SIZE:-STEP_SIZE)*PAN_DIR,0);
  if(abs(vertical)>DEAD_BAND)moveAxis(0,(vertical>0?STEP_SIZE:-STEP_SIZE)*TILT_DIR);
 }
 float pv=0,pa=0,pw=0,bv=0,ba=0,bw=0;
 if(panelOK){pv=panel.getBusVoltage_V()+panel.getShuntVoltage_mV()/1000.0;pa=panel.getCurrent_mA()/1000.0;pw=pv*pa;}
 if(batteryOK){bv=battery.getBusVoltage_V()+battery.getShuntVoltage_mV()/1000.0;ba=battery.getCurrent_mA()/1000.0;bw=bv*ba;}
 unsigned long now=millis();if(panelOK&&pw>0)energyWh+=pw*((now-energyTime)/3600000.0);energyTime=now;
 lcd.setCursor(0,0);lcd.print("P:");if(panelOK){lcd.print(pv,1);lcd.print("V ");lcd.print(pw,1);lcd.print("W ");}else lcd.print("meter missing ");
 lcd.setCursor(0,1);lcd.print("B:");if(batteryOK){lcd.print(bv,1);lcd.print("V ");}else lcd.print("--.-V ");lcd.print(panPos);lcd.print("/");lcd.print(tiltPos);lcd.print(" ");
 Serial.print("{\"tl\":");Serial.print(tl);Serial.print(",\"tr\":");Serial.print(tr);Serial.print(",\"bl\":");Serial.print(bl);Serial.print(",\"br\":");Serial.print(br);
 Serial.print(",\"pan\":");Serial.print(panPos);Serial.print(",\"tilt\":");Serial.print(tiltPos);
 Serial.print(",\"panel_v\":");Serial.print(pv,2);Serial.print(",\"panel_a\":");Serial.print(pa,3);Serial.print(",\"panel_w\":");Serial.print(pw,2);
 Serial.print(",\"battery_v\":");Serial.print(bv,2);Serial.print(",\"battery_a\":");Serial.print(ba,3);Serial.print(",\"battery_w\":");Serial.print(bw,2);
 Serial.print(",\"energy_wh\":");Serial.print(energyWh,3);Serial.print(",\"state\":\"");Serial.print(state);Serial.println("\"}");
}