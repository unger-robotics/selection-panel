#include "../Software/EspanaPWM/EspanaPWM.ino"
#include <cassert>
#include <algorithm>
int an(){return std::count(panel.licht,panel.licht+100,true);}
void press(int n,unsigned ms){
 gedruckt=n-1;tasten();zeit+=30;tasten();zeit+=ms-30;gedruckt=-1;tasten();zeit+=30;tasten();
}
int main(){
 setup();assert(bereit&&an()==0);
 for(int i=1;i<=100;i++){
   panel.alle(false);press(i,200);assert(an()==1&&panel.licht[i-1]);
   for(int j=0;j<104;j++)assert(leds[j]==(j==104-i));
   press(i,200);assert(an()==0);
 }
 for(int i=1;i<=100;i++){
   panel.alle(false);press(i,1000);
   for(int j=0;j<100;j++)assert(panel.licht[j]==(groupId[i-1]!=0&&groupId[j]==groupId[i-1]));
   panel.alle(false);
 }
 press(4,3000);assert(an()==100);press(100,3000);assert(!an());
 assert(auswerten("ALLE")&&an()==100);assert(auswerten("AUS")&&an()==0);
 assert(auswerten("STADT 100")&&an()==1&&panel.licht[99]);
 assert(auswerten("PLUS 10")&&an()==2);
 assert(!auswerten("STADT 101")&&!auswerten("STADT 0")&&!auswerten("AUS 2"));
 bool demo=true;for(int i=0;i<100;i++) demo=demo&&(groupId[i]==i/10+1);
 if(demo){
  assert(auswerten("REGION 1")&&an()==10);assert(auswerten("GRUPPE 2")&&an()==20);
  assert(auswerten("PLUS 25")&&an()==21&&panel.licht[24]);
  assert(auswerten("GRUPPE 1")&&an()==11);
  panel.alle(false);press(1,799);assert(an()==1);
  press(1,800);assert(an()==10);
  press(1,2499);assert(an()==0);
  press(1,2500);assert(an()==100);
  assert(auswerten("PWM 25")&&duty==191&&an()==100);
  assert(auswerten("PWM 0")&&an()==100);
  assert(auswerten("AUS")&&an()==0);
 }
 assert(auswerten("PWM 0")&&duty==255);assert(auswerten("PWM 100")&&duty==0);
 assert(auswerten("PWM 10")&&duty==230);assert(!auswerten("PWM 101"));
 puts("100 Einzeltasten, 100 Gruppentests, Alle/Aus, 104 Bits, PWM und Befehle bestanden.");
}
