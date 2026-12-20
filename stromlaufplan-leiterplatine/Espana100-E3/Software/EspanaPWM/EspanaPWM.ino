// Eigenständiger Test für XIAO ESP32-S3. Keine automatische Mediensteuerung.
#include <Arduino.h>
#include <esp_arduino_version.h>
#include "Steuerung.h"
#include <string.h>
constexpr int latchPin=1, psPin=2, oePin=3, taktPin=7, datenEin=8, datenAus=9;
Auswahl panel;
bool stabil[100]={}, roh[100]={}, bereit=false;
uint32_t geaendert[100]={},startzeit[100]={};
void takt(){
  delayMicroseconds(4);digitalWrite(taktPin,HIGH);
  delayMicroseconds(4);digitalWrite(taktPin,LOW);
}
void zeigen(){
  for(int s=0;s<104;s++){digitalWrite(datenAus,panel.senden(s));takt();}
  digitalWrite(latchPin,HIGH);delayMicroseconds(2);digitalWrite(latchPin,LOW);
}
void helligkeit(){
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(oePin,panel.sperrzeit());
#else
  ledcWrite(0,panel.sperrzeit());
#endif
}
void tasten(){
  bool update=false;
  digitalWrite(psPin,HIGH);delayMicroseconds(10);
  digitalWrite(psPin,LOW);delayMicroseconds(6);
  uint32_t jetzt=millis();
  for(int i=0;i<104;i++){
    // Q8 ist nach dem parallelen Laden bereits vor der ersten steigenden Flanke gültig.
    bool gedrueckt=!digitalRead(datenEin);takt();
    if(i>=100)continue;
    if(roh[i]!=gedrueckt){roh[i]=gedrueckt;geaendert[i]=jetzt;}
    if(gedrueckt==stabil[i]||uint32_t(jetzt-geaendert[i])<25)continue;
    stabil[i]=gedrueckt;
    if(gedrueckt)startzeit[i]=jetzt;
    else {panel.taste(i+1,uint32_t(jetzt-startzeit[i]));update=true;}
  }
  if(update)zeigen();
}
bool auswerten(const char* line){
  char cmd[16]={},rest;int n=-1;
  int anzahl=sscanf(line,"%15s %d %c",cmd,&n,&rest);
  if(strcmp(line,"ALLE")==0)panel.alle(true);
  else if(strcmp(line,"AUS")==0)panel.alle(false);
  else if(anzahl==2 && !strcmp(cmd,"PWM") && n>=0 && n<=100){panel.pwm=n;helligkeit();}
  else if(anzahl==2 && !strcmp(cmd,"STADT"))return panel.stadt(n,true);
  else if(anzahl==2 && !strcmp(cmd,"PLUS"))return panel.stadt(n,false);
  else if(anzahl==2 && !strcmp(cmd,"REGION"))return panel.gruppe(n,true);
  else if(anzahl==2 && !strcmp(cmd,"GRUPPE"))return panel.gruppe(n,false);
  else return false;
  return true;
}
void setup(){
  Serial.begin(115200);
  digitalWrite(oePin,HIGH);pinMode(oePin,OUTPUT);digitalWrite(oePin,HIGH);
  for(int p: {latchPin,psPin,taktPin,datenAus}){pinMode(p,OUTPUT);digitalWrite(p,LOW);}
  pinMode(datenEin,INPUT);zeigen();
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  if(!ledcAttach(oePin,500,8)){Serial.println("PWM FEHLER");return;}
#else
  if(!ledcSetup(0,500,8)){Serial.println("PWM FEHLER");return;}
  ledcAttachPin(oePin,0);
#endif
  helligkeit();bereit=true;
}
void loop(){
  if(!bereit){delay(100);return;}
  static char zeile[50];static unsigned len=0;static bool lang=false;
  for(int i=0;i<60&&Serial.available();i++){
    char c=Serial.read();if(c=='\r')continue;
    if(c=='\n'){
      zeile[len]=0;
      if(!lang&&auswerten(zeile)){zeigen();Serial.println("OK");}
      else Serial.println("FEHLER");
      len=0;lang=false;
    }else if(len+1<sizeof(zeile))zeile[len++]=c;
    else lang=true;
  }
  tasten();delay(2);
}
