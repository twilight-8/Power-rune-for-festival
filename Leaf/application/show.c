#include "main.h"
#include "can.h"
#include "bsp_ws2812.h"
#include "show.h"
#include "colors.h"
extern const uint8_t movie[];
static uint16_t frame;
static uint32_t start;
static uint8_t sent;
static void draw(unsigned strip,unsigned base,unsigned count){
 if(frame>=LIT){bsp_ws2812_fill(strip,0,0,0);return;}
 const uint8_t *data=movie+882u*frame+base;
 const unsigned base_color=offsets[frame<125u?frame:120u+frame/25u];
 for(unsigned i=0;i<count;i++){
   unsigned index=i;
   if(strip==2){ // logical x from hub, y down; physical DIN at target, top
     unsigned col=39-i/8,row=i%8;
     index=8*col+((col&1)?7-row:row);
   }
   const uint8_t *c=rgb[base_color+data[i]];
   bsp_ws2812_set_rgb(strip,index,1,c[0],c[1],c[2]);
 }
}
void show_init(void){
 CAN_FilterTypeDef a={0};
 a.FilterMode=CAN_FILTERMODE_IDMASK;
 a.FilterScale=CAN_FILTERSCALE_32BIT;
 a.FilterIdHigh=SYNC_ID<<5;
 a.FilterMaskIdHigh=0xffe0;
 a.FilterMaskIdLow=6;
 a.FilterFIFOAssignment=CAN_RX_FIFO0;
 a.FilterActivation=ENABLE;
 a.SlaveStartFilterBank=14;
 if(HAL_CAN_ConfigFilter(&hcan1,&a)!=HAL_OK||HAL_CAN_Start(&hcan1)!=HAL_OK)Error_Handler();
 start=HAL_GetTick();
}
void show_loop(void){
 uint32_t now=HAL_GetTick();
 unsigned sync=PERIOD;
 while(HAL_CAN_GetRxFifoFillLevel(&hcan1,CAN_RX_FIFO0)){
   CAN_RxHeaderTypeDef h;
   uint8_t p[8];
   if(HAL_CAN_GetRxMessage(&hcan1,CAN_RX_FIFO0,&h,p)!=HAL_OK)break;
   if(h.StdId==SYNC_ID&&h.DLC==8&&h.IDE==CAN_ID_STD&&h.RTR==CAN_RTR_DATA)sync=decode(p);
 }
 if(sync<PERIOD){
   if(frame!=sync||now-start>20){sent=0;frame=sync;}
   start=now;
 }else if(now-start>=40){
   frame=(frame+(now-start)/40)%PERIOD;start+=40*((now-start)/40);sent=0;
 }
 // Independent DMA channels, stagger their start times.
 static const uint16_t strips[][4]={{0,2,442,320},{12,1,0,262},{22,3,762,120},{28,0,262,88},{34,4,350,92}};
 if(sent<5&&now-start>=strips[sent][0]){
   const uint16_t *s=strips[sent++];
   draw(s[1],s[2],s[3]);
   bsp_ws2812_refresh_all();
 }
}
