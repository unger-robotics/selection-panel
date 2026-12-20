#pragma once
#include "Arduino.h"
enum {SPI_MODE0=0,SPI_MODE1=1,MSBFIRST=1};
struct SPISettings{uint32_t hz;int order,mode;};
struct SPImock{
 SPISettings s;
 void begin(int k,int miso,int mosi,int ss){assert(k==D8&&miso==D9&&mosi==D10&&ss==-1);}
 void beginTransaction(SPISettings v){s=v;assert(v.order==MSBFIRST);}
 void endTransaction(){}
 uint8_t transfer(uint8_t tx){
  uint8_t rx=0;for(int i=7;i>=0;i--){
   int before=cd[cd.size()-1];cd<<=1;cd.set(0);hc<<=1;hc.set(0,(tx>>i)&1);
   rx=(rx<<1)|(s.mode==SPI_MODE1?cd[cd.size()-1]:before);
  }return rx;
 }
};
inline SPImock SPI;
