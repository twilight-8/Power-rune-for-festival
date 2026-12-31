#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "show.h"
#include "bsp_switch.h"
#include "motor.h"
unsigned feedback_age;
static unsigned sw,tx,rx,sim_ms,pass,got[5],led,last;
static bool enabled,loss;
static uint8_t pkt[8];
static float pos;
float wheel_position(void){return pos;}
void motor_set_run(bool r){enabled=r;}
void motor_update(float dt){(void)dt;if(enabled)pos+=153.5f/6000;feedback_age=loss?feedback_age+1:0;}
switch_state_t bsp_switch_get(void){switch_state_t s={0};s.sw_run=sw;return s;}
void bsp_switch_poll(void){}
bool bsp_can1_pop(uint32_t *id,uint8_t *d){(void)id;(void)d;return false;}
bool bsp_can1_send(uint32_t id,const uint8_t d[8]){
 assert(id==SYNC_ID);tx++;for(int i=0;i<8;i++)pkt[i]=d[i];last=decode(pkt);assert(last<1650);rx=1;return true;
}
void bsp_ws2812_fill(uint8_t s,uint8_t r,uint8_t g,uint8_t b){
 if(!pass){led=r+g+b;if(last<=97)assert(led==53);if(last==123||last==124)assert(!led);if(last>=900)assert(led==0);if(last>=250&&last<900)assert(r>b);}
 else {assert(!r&&!g&&!b);got[s]++;}
}
void bsp_ws2812_set_rgb(uint8_t s,uint16_t idx,uint16_t count,uint8_t r,uint8_t g,uint8_t b){
 unsigned caps[]={88,262,320,120,92};assert(s<5&&idx<caps[s]&&count==1&&r<=32&&g<=32&&b<=32);got[s]++;
}
void bsp_ws2812_refresh_all(void){}
#include "Master/application/show.c"
#define ENABLE 1
#define HAL_OK 0
#define CAN_FILTERMODE_IDMASK 0
#define CAN_FILTERSCALE_32BIT 1
#define CAN_RX_FIFO0 0
#define CAN_ID_STD 0
#define CAN_RTR_DATA 0
int hcan1;
typedef struct {unsigned FilterMode,FilterScale,FilterIdHigh,FilterMaskIdHigh,FilterMaskIdLow,FilterFIFOAssignment,FilterActivation,SlaveStartFilterBank;} CAN_FilterTypeDef;
typedef struct {unsigned StdId,DLC,IDE,RTR;} CAN_RxHeaderTypeDef;
int HAL_CAN_Start(int *p){return 0;}
int HAL_CAN_ConfigFilter(int *p,CAN_FilterTypeDef *a){assert(a->FilterIdHigh==SYNC_ID<<5);return 0;}
void Error_Handler(void){assert(0);}
uint32_t HAL_GetTick(void){return sim_ms;}
unsigned HAL_CAN_GetRxFifoFillLevel(int *p,int fifo){return rx;}
int HAL_CAN_GetRxMessage(int *p,int fifo,CAN_RxHeaderTypeDef *h,uint8_t *d){
 *h=(CAN_RxHeaderTypeDef){SYNC_ID,8,0,0};for(int i=0;i<8;i++)d[i]=pkt[i];rx=0;return 0;
}
const uint8_t movie[882*900]={0};
#include "Leaf/application/show.c"
int main(void){
 show_init();
 sw=1;
 for(sim_ms=0;sim_ms<132000;sim_ms++){
  pass=0;festival_tick();assert(!enabled&&last==(sim_ms/40)%1650);
  pass=1;show_loop();assert(frame==last);
  if(sim_ms%40==39){unsigned caps[]={88,262,320,120,92};for(int i=0;i<5;i++){assert(got[i]==(last<900?caps[i]:1));got[i]=0;}}
 }
 assert(tx==3300);
 sw=0;pass=0;for(int i=0;i<300;i++)festival_tick();
 sw=1;for(int i=0;i<6000;i++)festival_tick();
 assert(enabled&&last>=148&&last<=151);
 loss=1;for(int i=0;i<60;i++)festival_tick();assert(!enabled);
 loss=0;for(int i=0;i<300;i++)festival_tick();assert(!enabled);
 sw=0;for(int i=0;i<300;i++)festival_tick();sw=1;for(int i=0;i<120;i++)festival_tick();assert(enabled);
 sw=0;for(int i=0;i<100;i++)festival_tick();assert(!enabled);
 puts("PASS: two full cycles, all channels, CAN frame sync, run interlock, feedback loss, stop");
}
