#include "wt_hub_tmr.h"

#define HUB_TMR_LOG_EN     1
#if HUB_TMR_LOG_EN
#define HUB_TMR_LOG(x,...)      printf("[WT_HUB_TMR]"x"\n",##__VA_ARGS__)
#else
#define HUB_TMR_LOG(...)
#endif

wt_hub_tmr_t hub_tmr_t[HW_TIMER_MAX];


static u8 reg_var(u8 tmr_dev,u16* var)
{
    if(tmr_dev>HW_TIMER_MAX)                    return 1;
    if(hub_tmr_t[tmr_dev].cnt_num>=CNT_NUM_MAX) return 1;
    wt_hub_tmr_t* t = &(hub_tmr_t[tmr_dev]);
    t->cnt_list[t->cnt_num] = var;
    t->cnt_num++;
    return 0;
}

static u8 reg_func(u8 tmr_dev,func_temp func,u16 cnt_max)
{
    if(tmr_dev>HW_TIMER_MAX)                      return 1;
    if(hub_tmr_t[tmr_dev].func_num>=FUNC_NUM_MAX) return 1;
    wt_hub_tmr_t* t = &(hub_tmr_t[tmr_dev]);
    t->func_list[t->func_num].func       = func;
    t->func_list[t->func_num].cnt_max    = cnt_max-1;
    t->func_num++;
    return 0;
}

AT(.com_text.wt_timer_cb)
static void wt_tmr1_callback(void)
{
    wt_hub_tmr_t* t = &hub_tmr_t[HW_TIMER1];
    for(u8 i = 0;i<t->cnt_num;i++)
    {
        (*(t->cnt_list[i]))++;
    }
    for(u8 i = 0;i<t->func_num;i++)
    {
        if(t->func_list[i].cnt >= t->func_list[i].cnt_max)
        {
            t->func_list[i].cnt = 0;
            t->func_list[i].func();
        }
        else
        {
            t->func_list[i].cnt++;
        }
    }
}
AT(.com_text.wt_timer_cb)
static void wt_tmr2_callback(void)
{
    wt_hub_tmr_t* t = &hub_tmr_t[HW_TIMER2];
    u16* cnt_temp;
    for(u8 i = 0;i<t->cnt_num;i++)
    {
        cnt_temp = t->cnt_list[i];
        *cnt_temp = *cnt_temp == 0xFFFF ? 0XFFFF : *cnt_temp+1;
    }
    for(u8 i = 0;i<t->func_num;i++)
    {
        if(t->func_list[i].cnt >= t->func_list[i].cnt_max)
        {
            t->func_list[i].cnt = 0;
            t->func_list[i].func();
        }
        else
        {
            t->func_list[i].cnt++;
        }
    }
}
AT(.com_text.wt_timer_cb)
static void wt_tmr3_callback(void)
{
   wt_hub_tmr_t* t = &hub_tmr_t[HW_TIMER3];
    for(u8 i = 0;i<t->cnt_num;i++)
    {
        (*(t->cnt_list[i]))++;
    }
    for(u8 i = 0;i<t->func_num;i++)
    {
        if(t->func_list[i].cnt >= t->func_list[i].cnt_max)
        {
            t->func_list[i].cnt = 0;
            t->func_list[i].func();
        }
        else
        {
            t->func_list[i].cnt++;
        }
    }
}
AT(.com_text.wt_timer_cb)
static void wt_tmr4_callback(void)
{
    wt_hub_tmr_t* t = &hub_tmr_t[HW_TIMER4];
    for(u8 i = 0;i<t->cnt_num;i++)
    {
        (*(t->cnt_list[i]))++;
    }
    for(u8 i = 0;i<t->func_num;i++)
    {
        if(t->func_list[i].cnt >= t->func_list[i].cnt_max)
        {
            t->func_list[i].cnt = 0;
            t->func_list[i].func();
        }
        else
        {
            t->func_list[i].cnt++;
        }
    }
}
u8 wt_hub_tmr_init(u8 tmr_dev, u32 cnt)
{
    if(tmr_dev>HW_TIMER_MAX) return 1;
    wt_hub_tmr_t* t = &hub_tmr_t[tmr_dev];
    memset(t,0,sizeof(wt_hub_tmr_t));
    t->register_var     = reg_var;
    t->register_func    = reg_func;
    switch(tmr_dev)
    {
        case HW_TIMER1:
            bsp_hw_timer_set(HW_TIMER1,cnt,wt_tmr1_callback);
            break;
        case HW_TIMER2:
            bsp_hw_timer_set(HW_TIMER2,cnt,wt_tmr2_callback);
            break;
        case HW_TIMER3:
            bsp_hw_timer_set(HW_TIMER3,cnt,wt_tmr3_callback);
            break;
        case HW_TIMER4:
            bsp_hw_timer_set(HW_TIMER4,cnt,wt_tmr4_callback);
            break;
    }
    return 0;
}
