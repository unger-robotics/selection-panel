#pragma once
#include <cstdint>
#include <cstdio>
#include <vector>
#include <initializer_list>
enum{HIGH=1,LOW=0,OUTPUT,INPUT};
struct Console{void begin(int){}void println(const char*){} int available(){return 0;}int read(){return 0;}}Serial;
uint32_t zeit=0;uint32_t millis(){return zeit;}
void delay(unsigned long){}void delayMicroseconds(unsigned){}void pinMode(int,int){}
int pos=0,gedruckt=-1,duty=0;
bool outBit=false;
std::vector<bool> regs,leds;
void digitalWrite(int p,int w){
 if(p==2&&w)pos=0;
 if(p==9)outBit=w;
 if(p==7&&w){pos++;regs.push_back(outBit);}
 if(p==1&&w)leds.assign(regs.end()-104,regs.end());
}
int digitalRead(int){return pos!=gedruckt;}
int ledcSetup(int,int,int){return 500;}void ledcAttachPin(int,int){}
bool ledcAttach(int,int,int){return true;}bool ledcWrite(int,unsigned d){duty=d;return true;}
