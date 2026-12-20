#pragma once
#include <stdint.h>
#include "Gruppen.h"
struct Auswahl {
  bool licht[100]={};
  unsigned pwm=10; // Anfangswert, alle Ausgänge beim Start aus
  void alle(bool wert){for(bool &bit:licht)bit=wert;}
  bool allesAn()const{for(bool bit:licht)if(!bit)return false;return true;}
  bool stadt(unsigned nr,bool solo){
    if(nr<1 || nr>100)return false;
    if(solo)alle(false);
    licht[nr-1]=solo || !licht[nr-1];return true;
  }
  bool gruppe(unsigned g,bool solo){
    if(g<1||g>100)return false;
    bool gefunden=false, komplett=true;
    for(int i=0;i<100;i++)if(groupId[i]==g){gefunden=true;komplett&=licht[i];}
    if(!gefunden)return false;
    if(solo)alle(false);
    for(int i=0;i<100;i++)if(groupId[i]==g)licht[i]=solo||!komplett;
    return true;
  }
  void taste(unsigned nr,uint32_t ms){
    if(nr<1||nr>100)return;
    if(ms>=2500)alle(!allesAn());
    else if(ms>=800)gruppe(groupId[nr-1],false);
    else stadt(nr,false);
  }
  // U13 zuerst, dann U12 ... U1. QH zuerst, QA zuletzt.
  bool senden(int bit)const {int n=103-bit;return n>=0&&n<100&&licht[n];}
  unsigned sperrzeit()const{return (255*(100-pwm)+50)/100;}
};
