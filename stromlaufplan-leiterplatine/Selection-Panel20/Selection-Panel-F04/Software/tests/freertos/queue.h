#pragma once
#include "Arduino.h"
struct Queue{unsigned cap;size_t len;std::deque<std::string>q;};
using QueueHandle_t=Queue*;
inline QueueHandle_t xQueueCreate(unsigned cap,size_t len){return new Queue{cap,len,{}};}
inline int xQueueSend(Queue* q,const void* p,int){if(q->q.size()==q->cap)return 0;q->q.emplace_back((const char*)p,q->len);return 1;}
inline int xQueueReceive(Queue* q,void* p,int wait){
 if(q->q.empty()){if(wait)throw Finished{};return 0;}
 memcpy(p,q->q.front().data(),q->len);q->q.pop_front();return 1;
}
