#pragma once
#include <stdint.h>
#define PERIOD 1650u
#define LIT 900u
#define SYNC_ID 0x166u
static inline void pack_frame(uint8_t *p,uint16_t f){
 p[0]='N';p[1]='Y';p[2]=27;p[3]=1;p[4]=f;p[5]=f>>8;p[6]=~p[4];p[7]=~p[5];
}
static inline unsigned decode(const uint8_t *p){
 unsigned f=p[4]+256u*p[5];
 if(p[0]!='N'||p[1]!='Y'||p[2]!=27||p[3]!=1||(p[4]^p[6])!=255||(p[5]^p[7])!=255||f>=PERIOD)return PERIOD;
 return f;
}
