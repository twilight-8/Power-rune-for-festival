/* Only the HAL endpoint is simulated. Decode real BSP PWM samples as GRB. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "main.h"
#include "arm_trial.h"
#include "config_light.h"
#include "config_ws2812.h"
#include "buff_christmas_lut.h"
#include "bsp_ws2812.h"

typedef struct { TIM_HandleTypeDef *tim; uint32_t ch; uint16_t n; } desc;
static const desc channels[6] = WS2812_STRIP_TBL;
static const uint8_t slots[] = {28,12,0,22,34};
static const uint8_t third[] = {BUFF_XMAS_HAT,BUFF_XMAS_TREE,BUFF_XMAS_STAR,BUFF_XMAS_GIFT,BUFF_XMAS_SANTA};
TIM_HandleTypeDef htim3, htim4;
static uint8_t rgb[5][320][3];
static unsigned now, pending_until, sends[5], active_channel;
static TIM_HandleTypeDef *busy;

int HAL_TIM_PWM_Start_DMA(TIM_HandleTypeDef *tim, uint32_t ch, uint32_t *data, uint16_t n)
{
    const uint16_t *p=(const uint16_t *)data;
    unsigned k=0;
    assert(!busy);
    while (k<5 && (channels[k].tim!=tim || channels[k].ch!=ch)) ++k;
    assert(k<5 && n==channels[k].n*24+90);
    assert(now%50==slots[k]);
    ++sends[k];
    for (unsigned i=0;i<channels[k].n;i++) {
        for (unsigned j=0;j<3;j++) {
            uint8_t v=0;
            for (unsigned bit=0;bit<8;bit++,p++) {
                assert(*p==10 || *p==25);
                v=(uint8_t)((v<<1)|(*p==25));
            }
            rgb[k][i][j==0?1:j==1?0:2]=v;
        }
    }
    for (unsigned i=0;i<90;i++) assert(*p++==0);
    busy=tim;
    active_channel=1u<<(ch/4);
    pending_until=now+(n+799u)/800u;
    return HAL_OK;
}

static int lit(unsigned k,unsigned i)
{
    return (rgb[k][i][0] | rgb[k][i][1] | rgb[k][i][2])!=0;
}
static void check_frame(unsigned t)
{
    unsigned count=0;
    for (unsigned i=0;i<320;i++) count+=lit(SLV_STRIP_ARM,i);
    assert(count>30 && count<200);
#if TRIAL_PHOTO_MS > 0
    if (t<TRIAL_PHOTO_MS) {
        for (unsigned i=0;i<320;i+=64) {
            assert(!memcmp(rgb[2][i],    (uint8_t[]){46,0,0},3));
            assert(!memcmp(rgb[2][i+7],  (uint8_t[]){0,0,44},3));
            assert(!memcmp(rgb[2][i+8],  (uint8_t[]){0,32,0},3));
            assert(!memcmp(rgb[2][i+15], (uint8_t[]){36,24,0},3));
        }
        for (unsigned k=0;k<5;k++) if(k!=SLV_STRIP_ARM)
            for (unsigned i=0;i<channels[k].n;i++) assert(!lit(k,i));
        return;
    }
#endif
    unsigned scene=(t-TRIAL_PHOTO_MS)/5000u, f=((t-TRIAL_PHOTO_MS)/50u)%100u;
    unsigned icon=scene==0?BUFF_XMAS_STAR:scene==1?BUFF_XMAS_TREE:
                  scene==2?third[TRIAL_POSITION?TRIAL_POSITION-1u:f/20]:BUFF_XMAS_HAT;
    for (unsigned x=0;x<40;x++) assert(!lit(2,arm_index(x,7)));
    for (unsigned i=0;i<262;i++) {
        int expect=buff_xmas_pattern[icon][i]!=0;
        if (scene==1 && f<=buff_xmas_tree_start[i]) expect=0;
        assert(lit(1,i)==expect);
    }
    for (unsigned k=0;k<5;k++) if (k!=1 && k!=2)
        for (unsigned i=0;i<channels[k].n;i++) assert(lit(k,i));
}
int main(int argc,char **argv)
{
    uint8_t seen[320]={0};
    FILE *out=argc==2?fopen(argv[1],"wb"):NULL;
    if (argc==2) assert(out);
    for (unsigned x=0;x<40;x++) for (unsigned y=0;y<8;y++) {
        unsigned i=arm_index(x,y);
        assert(i<320 && !seen[i]); seen[i]=1;
    }
    assert(arm_index(40,0)==320 && arm_index(0,8)==320);
    bsp_ws2812_init();
    for (now=0; now<TRIAL_PERIOD_MS*2u; now++) {
        if (busy && now>=pending_until) {
            busy->Channel=active_channel;
            HAL_TIM_PWM_PulseFinishedCallback(busy);
            busy->Channel=0; busy=NULL;
        }
        unsigned t=now%TRIAL_PERIOD_MS;
        trial_tick_ms((uint16_t)t);
        bsp_ws2812_refresh_all();
        if (now%50==49) {
            assert(!busy);
            check_frame(t);
            if (out && now<TRIAL_PERIOD_MS) {
                assert(fwrite(rgb[2],3,320,out)==320);
                assert(fwrite(rgb[1],3,262,out)==262);
            }
        }
    }
    for (unsigned k=0;k<5;k++) assert(sends[k]==TRIAL_PERIOD_MS*2u/50u);
    if (out) fclose(out);
    return 0;
}
