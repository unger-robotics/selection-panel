#include "drivers/cd4021.h"
#include "drivers/hc595.h"
#include "bitops.h"
#include <iostream>
#include <random>
void setup();
static unsigned slot(unsigned id) {
    unsigned module=0;
    while(id>10){module++;id-=10;}
    return 16*module + id-1;
}
static Chain button(unsigned id){
    Chain bits;
    bits.set();
    if(id)bits.reset(bits.size()-1-slot(id));
    return bits;
}
static void simulate(){
    if(tick>400)throw Finished{};
    const unsigned id=tick<=60?10:tick<=120?0:tick<=180?(PANEL_MODULES>1?11:1):tick<=240?0:tick<=300?LED_COUNT:0;
    parallel_input=button(id);
}
int main(){
    static_assert(LED_BYTES==2*PANEL_MODULES && BTN_BYTES==LED_BYTES);
    static_assert(BTN_COUNT==10*PANEL_MODULES && BTN_COUNT==LED_COUNT);
    SpiBus bus;Cd4021 btn;Hc595 leds;bus.begin(D8,D9,D10);btn.init();
    hc.set();latch.set();leds.init(bus);
    assert(latch.none()&&trace.substr(0,3)=="LAP");
    std::mt19937 gen(20261219);
    for(int test=0;test<=BTN_COUNT+1026;test++){
        uint8_t raw[BTN_BYTES]={},l[LED_BYTES]={};
        Chain want;
        parallel_input.set();
        for(unsigned id=1;id<=BTN_COUNT;++id){
            bool on=test<=BTN_COUNT?(id==unsigned(test)):test==BTN_COUNT+1||bool(gen()&1);
            if(on){want.set(slot(id));parallel_input.reset(parallel_input.size()-1-slot(id));}
        }
        btn.readRaw(bus,raw);
        assert(SPI.s.mode==SPI_MODE1);
        for(unsigned id=1;id<=BTN_COUNT;id++){
            assert(activeLow_pressed(raw,id)==want.test(slot(id)));
            led_set(l,id,activeLow_pressed(raw,id));
        }
        for(unsigned n=1;n<LED_BYTES;n+=2)l[n]|=0xfc;
        leds.write(bus,l);
        assert(SPI.s.mode==SPI_MODE0 && latch==want);
    }
    setup();assert(io&&serial);step=simulate;
    try{io(nullptr);}catch(const Finished&){}
    assert(latch.count()==1 && latch.test(slot(LED_COUNT)));
    try{serial(nullptr);}catch(const Finished&){}
    for(unsigned id: {10u,PANEL_MODULES>1?11u:1u,unsigned(LED_COUNT)}){
        char msg[40];snprintf(msg,sizeof msg,"PRESS %03u",id);
        assert(Serial.out.find(msg)!=std::string::npos);
    }
    std::cout<<PANEL_MODULES<<" modules / "<<unsigned(BTN_COUNT)<<" pairs / "<<BTN_BYTES<<" bytes: RX, TX, masks, boot, debounce, PRESS OK\n";
}
