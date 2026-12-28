/* Standalone light-board trial. No motor, CAN or scoring logic. */
#include "arm_trial.h"
#include "buff_christmas_lut.h"
#include "config_ws2812.h"
#include "config_light.h"
#include "bsp_ws2812.h"

#if WS_LED_NUM_ARM != 320u || WS_LED_NUM_TARGET != BUFF_XMAS_LED_COUNT
#error "Expected a 40 x 8 arm and 262 LEDs on the target"
#endif
#define WIDTH 40u
#define HEIGHT 8u
#define GLYPH_WIDTH 5u
#define PITCH 6u

/* x increases towards the target, y downwards. No invalid input wraps. */
uint16_t arm_index(uint8_t x, uint8_t y)
{
    uint8_t col, row;
    if (x >= WIDTH || y >= HEIGHT) return WS_LED_NUM_ARM;
    col = ARM_ZERO_AT_TARGET ? (uint8_t)(39u-x) : x;
    row = ARM_ZERO_AT_TOP ? y : (uint8_t)(7u-y);
    if (ARM_SNAKE && (col & 1u)) row = (uint8_t)(7u-row);
    return (uint16_t)(col * HEIGHT + row);
}

enum { SP, M, E, R, Y, C, H, I, S, T, A, D1, D2, D3, D4, D5 };
/* Top pixel is the least significant bit. Row 7 stays off under the text. */
static const uint8_t glyph[][5] = {
    {0,0,0,0,0}, {127,2,12,2,127}, {127,73,73,73,65},
    {127,9,25,41,70}, {3,4,120,4,3}, {62,65,65,65,34},
    {127,8,8,8,127}, {65,65,127,65,65}, {70,73,73,73,49},
    {1,1,127,1,1}, {126,9,9,9,126},
    {0,66,127,64,0}, {66,97,81,73,70}, {33,65,73,77,51},
    {24,20,18,127,16}, {39,69,69,69,57}
};
static const uint8_t words[] = {M,E,R,R,Y,SP,C,H,R,I,S,T,M,A,S,SP,SP};
static const uint8_t scene3[5] = {
    BUFF_XMAS_HAT, BUFF_XMAS_TREE, BUFF_XMAS_STAR, BUFF_XMAS_GIFT, BUFF_XMAS_SANTA
};

static void dot(uint16_t i, uint8_t r, uint8_t g, uint8_t b)
{
    bsp_ws2812_set_rgb(SLV_STRIP_ARM,i,1u,r,g,b);
}

static void paint_column(uint8_t x, uint8_t bits)
{
    uint8_t y;
    for (y=0; y<7u; ++y)
        if (bits & (1u << y)) dot(arm_index(x,y),9u,10u,12u);
}

#if TRIAL_PHOTO_MS > 0
static void arm_photo(void)
{
    uint8_t tile, x;
    bsp_ws2812_fill(SLV_STRIP_ARM,0u,0u,0u);
    for (tile=0; tile<5u; ++tile) {
        /* Keep the colored key in raw DIN order for every 64-pixel section.
           The two key columns are excluded from the digit for either direction. */
        uint16_t base = (uint16_t)(64u*tile);
        for (x=0; x<GLYPH_WIDTH; ++x) {
            uint8_t xx = (uint8_t)(8u*tile + (ARM_ZERO_AT_TARGET ? 0u : 3u) + x);
            paint_column(xx, glyph[D1+tile][x]);
        }
        dot(base,    46u, 0u, 0u);       /* first column: red, blue */
        dot(base+7u,  0u, 0u,44u);
        dot(base+8u,  0u,32u, 0u);       /* second column: green, yellow */
        dot(base+15u,36u,24u, 0u);
    }
}

#endif

static void arm_words(uint16_t frame)
{
    uint8_t x;
    const uint16_t period=(uint16_t)(sizeof(words)*PITCH);
    /* 102 columns in 100 ticks: one seamless pass per 5-second scene. */
    uint16_t offset=(uint16_t)((frame*period/100u + period-4u)%period);
    bsp_ws2812_fill(SLV_STRIP_ARM,0u,0u,0u);
    for (x=0; x<WIDTH; ++x) {
        uint16_t column=(uint16_t)((offset+x)%period);
        uint8_t dx=(uint8_t)(column%PITCH);
        if (dx<GLYPH_WIDTH) paint_column(x,glyph[words[column/PITCH]][dx]);
    }
}

static uint8_t scale(uint8_t c, uint16_t level)
{
    return (uint8_t)(((uint16_t)c*level+50u)/100u);
}

static void target_show(uint8_t scene, uint16_t frame)
{
    uint8_t pattern;
    uint16_t i;
    if (scene==0u) pattern=BUFF_XMAS_STAR;
    else if (scene==1u) pattern=BUFF_XMAS_TREE;
    else if (scene==2u) {
#if TRIAL_POSITION == 0
        pattern=scene3[frame/20u];
#else
        pattern=scene3[TRIAL_POSITION-1];
#endif
    } else pattern=BUFF_XMAS_HAT;
    bsp_ws2812_fill(SLV_STRIP_TARGET,0u,0u,0u);
    for (i=0; i<BUFF_XMAS_LED_COUNT; ++i) {
        uint8_t id=buff_xmas_pattern[pattern][i];
        uint16_t level=40u;
        const uint8_t *rgb;
        if (id==0u) continue;
        if (scene==1u) {
            uint16_t start=buff_xmas_tree_start[i];
            if (frame<=start) continue;
            if (frame-start < (int)BUFF_XMAS_FADE_TICKS)
                level=(uint16_t)(level*(frame-start)/BUFF_XMAS_FADE_TICKS);
        }
        if (pattern==BUFF_XMAS_STAR) {
            uint16_t t=frame%50u;
            level=(uint16_t)(26u+(t>25u?50u-t:t));
        }
        if (pattern==BUFF_XMAS_TREE && (id==8u || id==9u) && ((frame/8u+i)&1u))
            level=(uint16_t)(level/2u);
        rgb=buff_xmas_rgb[id];
        bsp_ws2812_set_rgb(SLV_STRIP_TARGET,i,1u,
            scale(rgb[0],level),scale(rgb[1],level),scale(rgb[2],level));
    }
}

static void trim(uint8_t strip, uint16_t count, uint8_t scene, uint16_t frame)
{
    uint16_t i;
    for (i=0; i<count; ++i) {
        uint8_t band=(uint8_t)(((i+frame/3u)/5u)&1u);
        uint8_t r=0u,g=0u,b=0u;
        if (scene==0u) {r=7u;g=4u;}
        else if (scene==3u && band) {r=4u;g=4u;b=4u;}
        else if (band) g=7u;
        else r=9u;
        bsp_ws2812_set_rgb(strip,i,1u,r,g,b);
    }
}

void trial_tick_ms(uint16_t time_ms)
{
    /* Each strip starts once per frame. At 800 kbit/s the longest transfer
       is 9.713 ms. Stagger starts so no two transfers have to overlap. */
    uint16_t slot=time_ms%50u;
    uint16_t frame;
    uint8_t scene;
#if TRIAL_PHOTO_MS > 0
    if (time_ms < TRIAL_PHOTO_MS) {
        switch (slot) {
        case 0:  arm_photo();break;
        case 12: bsp_ws2812_fill(SLV_STRIP_TARGET,0u,0u,0u);break;
        case 22: bsp_ws2812_fill(SLV_STRIP_ARM_SIDE,0u,0u,0u);break;
        case 28: bsp_ws2812_fill(SLV_STRIP_UP,0u,0u,0u);break;
        case 34: bsp_ws2812_fill(SLV_STRIP_DOWN,0u,0u,0u);break;
        default: break;
        }
        return;
    }
#endif
    frame=(uint16_t)(((time_ms-TRIAL_PHOTO_MS)/50u)%400u);
    scene=(uint8_t)(frame/100u);
    frame%=100u;
    switch (slot) {
    case 0:  arm_words(frame);break;
    case 12: target_show(scene,frame);break;
    case 22: trim(SLV_STRIP_ARM_SIDE,WS_LED_NUM_ARM_SIDE,scene,frame);break;
    case 28: trim(SLV_STRIP_UP,WS_LED_NUM_UP,scene,frame);break;
    case 34: trim(SLV_STRIP_DOWN,WS_LED_NUM_DOWN,scene,frame);break;
    default: break;
    }
}
