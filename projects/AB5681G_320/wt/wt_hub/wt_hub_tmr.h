#ifndef _WT_HUB_TMR_H_
#define _WT_HUB_TMR_H_
#include "include.h"
#define  CNT_NUM_MAX    20
#define  FUNC_NUM_MAX   3

typedef void(*func_temp)(void);

typedef struct{
u16         cnt;//计数
u16         cnt_max;//最大计数值
func_temp   func;
}tmr_func_t;

typedef struct{
    u8                  cnt_num;
    u8                  func_num;
    u16*                cnt_list[CNT_NUM_MAX];
    tmr_func_t          func_list[FUNC_NUM_MAX];
    u8 (*register_var)  (u8 tmr_dev,u16* var);
    u8 (*register_func) (u8 tmr_dev,func_temp func,u16 cnt_max);
}wt_hub_tmr_t;
extern wt_hub_tmr_t hub_tmr_t[HW_TIMER_MAX];

u8 wt_hub_tmr_init(u8 tmr_dev, u32 cnt);
#endif//_WT_HUB_TMR_H_
