#include <cassert>
#include <cstdio>
#include "../firmware/Motion_Sense/Counter.h"
int main() {
  Counter c;
  assert(c.update(true,false,0)==Passage::None);
  assert(c.state()==State::WaitClear);
  c.update(false,false,1);
  c.update(true,false,100);
  assert(c.update(true,true,300)==Passage::Enter && c.count()==1);
  assert(c.update(true,true,500)==Passage::None && c.count()==1);
  c.update(false,true,600); c.update(false,false,700);
  c.update(false,true,900);
  assert(c.update(true,true,1100)==Passage::Exit && c.count()==0);
  c.update(false,false,1200);
  c.update(false,true,1300);
  assert(c.update(true,false,1500)==Passage::Exit && c.count()==0);
  c.update(false,false,1600);
  c.update(true,true,1700); c.update(false,true,1800);
  assert(c.count()==0 && c.state()==State::WaitClear);
  c.update(false,false,1900); c.update(true,false,2000);
  assert(c.update(false,true,4000)==Passage::None && c.count()==0);
  c.update(false,false,4100); c.update(true,false,4200);
  c.update(false,false,4300); // gap between sensors allowed
  assert(c.update(false,true,4400)==Passage::Enter && c.count()==1);
  for(unsigned i=0;i<10050;i++) c.increment();
  assert(c.count()==Counter::maxCount);
  for(unsigned i=0;i<10050;i++) c.decrement();
  assert(c.count()==0);
  Counter wrap; wrap.update(false,false,0xffffff00u);
  wrap.update(true,false,0xffffff10u);
  assert(wrap.update(false,true,0x00000010u)==Passage::Enter);
  Zone z; assert(!z.update(true)); assert(z.update(true));
  assert(z.update(false)); assert(!z.update(false));
  assert(!z.update(true)); assert(!z.update(false));
  DebouncedButton b;
  assert(!b.update(true,100)); assert(!b.update(false,110));
  assert(!b.update(true,120)); assert(!b.update(true,149));
  assert(b.update(true,150)); assert(!b.update(true,500));
  assert(!b.update(false,510)); assert(!b.update(false,540));
  assert(!b.update(true,550)); assert(b.update(true,580));
  puts("PASS: startup blocked, entry, exit, held sensors, zero floor, ambiguous order, timeout, gap, saturation, rollover, zone filtering, button debounce.");
}
