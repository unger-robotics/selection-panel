#pragma once
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <cstdarg>
#include <string>
#include <vector>
#include <deque>
#include <cassert>
using BaseType_t=int;using UBaseType_t=unsigned;using TickType_t=uint32_t;
enum {D0=1,D1=2,D2=3,D8=7,D9=8,D10=9,OUTPUT=1,INPUT_PULLUP=2,HIGH=1,LOW=0};
struct MockSerial {
 std::string out,in;
 void begin(int){} void print(unsigned v){out+=std::to_string(v);} void print(int v){out+=std::to_string(v);}
 void print(const char* x){out+=x;} void print(char x){out+=x;}
 void println(const char* x=""){out+=x;out+='\n';}
 template<typename...Args>void printf(const char*,Args...){}
 void flush(){} int available(){return in.size();} int read(){int v=in[0];in.erase(0,1);return v;}
};
inline MockSerial Serial;
inline struct {unsigned getFreeHeap(){return 12345;}}ESP;
inline unsigned tick=0; inline uint32_t millis(){return tick;}
inline void delay(int){} inline void delayMicroseconds(int){} inline void pinMode(int,int){}
#include <bitset>
using Chain=std::bitset<16*PANEL_MODULES>;
inline Chain parallel_input,cd,hc,latch;
inline std::string trace;
inline void digitalWrite(int pin,int val){
 if(pin==D1 && val)cd=parallel_input;
 if(pin==D0 && val){latch=hc;trace+='L';}
}
inline int digitalRead(int pin){assert(pin==D9);return cd[cd.size()-1];}
inline void ledcSetup(int,int,int){} inline void ledcAttachPin(int,int){trace+='A';}inline void ledcWrite(int,int duty){if(duty!=255)trace+='P';}
#include "freertos/FreeRTOS.h"
