#ifndef _FUNC_H
#define _FUNC_H

#include "common/msgbox.h"
#include "common/listbox.h"
#include "common/func_switching.h"
#include "func_clock.h"
#include "func_bt.h"
#include "common/func_idle.h"
#include "common/func_lowpwr.h"
#include "func_bt_dut.h"
#include "func_manage.h"

#define TICK_IGNORE_KEY            700      //忽略700ms内的部分消息

//task number
enum {
    FUNC_NULL = 0,
    FUNC_CLOCK,                         //时钟表盘
    FUNC_CLOCK_PREVIEW,                 //时钟表盘预览
    FUNC_BT,                            //蓝牙播放器(控制手机音乐)
    FUNC_BT_RING,                       //来电界面
    FUNC_BT_CALL,                       //通话界面
    FUNC_CHARGE,                        //充电界面
    FUNC_OTA_UI_MODE,                   //OTA UI模式，更新UI时候如果GUI在动作容易导致死机；
    FUNC_ADC_PWM_DEMO,                  //ADC、PWM使用示例
    FUNC_PICTURE_DEMO,  //XWX
    FUNC_SPEAKER,
    FUNC_PWROFF,
    FUNC_BT_DUT,
    FUNC_IDLE,
    FUNC_MAX_NUM,                       //用于计数
};

//task control block
typedef struct {
    void *f_cb;                                     //当前任务控制指针
    compo_form_t *frm_main;                         //当前窗体
    void *msg_cb;                                   //对话框控制指针
    u32 enter_tick;                                 //记录进入func的tick
    u8 sta;                                         //cur working task number
    u8 last;                                        //lask task number
    u8 menu_style;                                  //菜单样式
    u8 menu_idx;                                    //菜单编号
    int32_t menu_idx_angle;                         //菜单编号角度
    u8 sta_break;                                   //被中断的任务
    u8 sort_cnt;                                    //快捷任务个数
    u8 tbl_sort[MAX_FUNC_SORT_CNT];                 //快捷任务表
    u8  flag_sort       : 1,                        //已进入快捷任务
        flag_animation  : 1;                        //入场动画

    void (*mp3_res_play)(u32 addr, u32 len);        //各任务的语音播报函数接口
    void (*set_vol_callback)(u8 dir);               //设置音量的回调函数，用于各任务的音量事件处理。
} func_cb_t;


extern func_cb_t func_cb;
extern const u8 func_sort_table[];     //任务切换排序table

ALWAYS_INLINE void func_mp3_res_play(u32 addr, u32 len)
{
    if (func_cb.mp3_res_play) {
        func_cb.mp3_res_play(addr, len);
    }
}

ALWAYS_INLINE void func_set_vol_callback(u8 dir)
{
    if (func_cb.set_vol_callback) {
        func_cb.set_vol_callback(dir);
    }
}

void func_run(void);
compo_form_t *func_create_form(u8 sta);     //根据任务名创建窗体

void func_switch_prev(bool flag_auto);
void func_switch_next(bool flag_auto,bool flag_loop);

u8 get_funcs_total(void);
void func_process(void);
void func_message(size_msg_t msg);
void evt_message(size_msg_t msg);

void func_switch_to(u8 sta, u16 switch_mode);
void func_backing_to(void);                     //页面滑动回退功能
void func_back_to(void);                        //页面按键回退功能
u8 func_directly_back_to(void);                 //页面直接回退,无动画效果

void func_clock_preview_switch(u8 inout);      //进出表盘预览

#endif // _FUNC_H
