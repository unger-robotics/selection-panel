#pragma once
using SemaphoreHandle_t=void*;
inline void* xSemaphoreCreateMutex(){return nullptr;}inline void xSemaphoreTake(void*,int){}inline void xSemaphoreGive(void*){}
