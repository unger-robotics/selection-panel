#pragma once
#include "Arduino.h"
constexpr int pdTRUE=1,portMAX_DELAY=9999;
inline int pdMS_TO_TICKS(int n){return n;} inline int xTaskGetTickCount(){return tick;}
using Task=void(*)(void*);inline Task io=nullptr,serial=nullptr;inline void(*step)()=nullptr;
struct Finished{};
inline void xTaskCreatePinnedToCore(Task f,const char* name,int,void*,int,void*,int){if(std::string(name)=="IO") io=f;else serial=f;}
inline void vTaskDelay(int){}
inline void vTaskDelayUntil(TickType_t*,int dt){tick+=dt;step();}
