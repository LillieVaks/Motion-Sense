#pragma once
#include <stdint.h>
class LiquidCrystal {
public:
  LiquidCrystal(uint8_t,uint8_t,uint8_t,uint8_t,uint8_t,uint8_t){}
  void begin(uint8_t,uint8_t){}
  void setCursor(uint8_t,uint8_t){}
  void print(const char*){}
};
