#ifndef _WT_HUB_UI_H_
#define _WT_HUB_UI_H_
#include "include.h"
typedef enum{
    P_NORMAL=0,
    P_UP,
    P_DOWN,
    P_LEFT,
    P_RIGHT,
    P_MAX,
}SCREEN_PUSH_MODE;
typedef struct{
    u8  mode;
    u16 x1;
    u16 y1;
    u16 x2;
    u16 y2;
    u16 interval;
    u16 cnt;
    void (*push_func)(void);
}screen_push_mode;
typedef struct{
    u8                       cur_dis_mode;
    u8                       ani_speed:4;
    u8                       singl_speed:4;
    u8                       overlay_num;
    u8                       overlay_max;
    u16                      cur_dis_index;
    screen_push_mode         push_mode;

    u8  (*wt_ui_destroy)     (void);
    u8  (*wt_display)        (u16 index,u8 speed,u8 mode,u8 interval);
    u8  (*wt_overlay)        (u8* data,u16 len);
    u8  (*wt_ani_status)     (u8 status);
    u8  (*wt_ani_speed)      (u8 speed);
    u8  (*wt_qr_display)     (u8* data,u16 len,u16 qr_wide);
    u8  (*wt_singl_set_ui)   (u16 index,u8 speed,u8 mode);
    u8  (*wt_singl_display)  (void);
}wt_hub_ui_t;
extern wt_hub_ui_t hub_ui_t;

u8 wt_hub_ui_init(void);

#endif//_WT_HUB_UI_H_
