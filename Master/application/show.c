#include "bsp_can.h"
#include "bsp_switch.h"
#include "bsp_ws2812.h"
#include "motor.h"
#include "config_motor.h"
#include "show.h"
#include <math.h>
extern unsigned feedback_age;
extern float wheel_position(void);
static unsigned ticks,ready,running,phase;
static float origin;
static void publish(unsigned f){
 uint8_t data[8];
 pack_frame(data,f);
 bsp_can1_send(SYNC_ID,data);
 float l=f>=LIT?0.0f:1.0f;
 if(f<125){// R is the final point of the inward fade (frames 97..123).
   float q=f<=97?1.0f:f>=123?0.0f:(123-f)/26.0f;
   l=q*q*(3-2*q);}
 if(f<250)bsp_ws2812_fill(0,9*l,18*l,26*l);
 else bsp_ws2812_fill(0,28*l,18*l,2*l);
}
void festival_tick(void){
 uint32_t id;
 uint8_t rx[8];
 while(bsp_can1_pop(&id,rx)){}
 if(!(ticks%20)){
   bsp_switch_poll();
   if(!bsp_switch_get().sw_run){
     running=0;
     if(ticks>=200)ready=1;
   }else if(ready){
     ready=0;
     if(feedback_age<20){
       running=1;origin=wheel_position();phase=0;
     }
   }
 }
 if(feedback_age>=50){running=0;ready=0;}
 motor_set_run(running!=0);
 motor_update(.001f);
 if(!(phase%40)){
   unsigned frame=phase/40;
   if(running){
     // Relative shaft turns. SW2 rising edge defines the mechanical origin.
     float turns=(wheel_position()-origin)/MOTOR_CIRCLE_NUM;
     if(turns>=11.0f){origin+=11.0f*MOTOR_CIRCLE_NUM;turns-=11.0f;}
     if(turns<0)turns=0;
     frame=((unsigned)(turns*150+.5f))%PERIOD;
     phase=frame*40;
   }
   publish(frame);
 }
 bsp_ws2812_refresh_all();
 ticks++;phase=(phase+1)%(PERIOD*40);
}
