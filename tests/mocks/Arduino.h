#pragma once
#include <stdint.h>
constexpr uint8_t LOW=0,HIGH=1,INPUT=0,OUTPUT=1,A0=14,A1=15,A2=16,A3=17,A4=18,A5=19;
inline void digitalWrite(uint8_t,uint8_t){}
inline void pinMode(uint8_t,uint8_t){}
inline uint8_t digitalRead(uint8_t){return HIGH;}
inline void delayMicroseconds(unsigned){}
inline unsigned long pulseIn(uint8_t,uint8_t,unsigned long){return 0;}
inline uint32_t millis(){static uint32_t t=0; return t++;}
