#include "include.h"

#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif

#define FUNC_CREATE_CNT                       ((int)(sizeof(tbl_func_create) / sizeof(tbl_func_create[0])))
#define FUNC_ENTRY_CNT                        ((int)(sizeof(tbl_func_entry) / sizeof(tbl_func_entry[0])))

typedef struct func_t_ {
    int func_idx;
    void *func;
} func_t;

//extern void func_clock(void);
//extern void func_clock_preview(void);
//extern void func_charge(void);
extern void func_idle(void);
//extern void func_bt(void);
//extern void func_bt_ring(void);
//extern void func_bt_call(void);
extern void func_ota_ui(void);
extern void func_adc_pwm_demo(void);
extern void func_picture_demo(void);//xwx

//extern void func_wt_demo(void);//xwx



//compo_form_t *func_clock_form_create(void);
//compo_form_t *func_bt_form_create(void);
//compo_form_t *func_clock_preview_form_create(void);
//compo_form_t *func_charge_form_create(void);
compo_form_t * func_adc_pwm_demo_form_create(void);
compo_form_t * func_picture_form_create(void);//xwx
extern compo_form_t* func_wt_form_create(void);
//compo_form_t * func_wt_form_create(void);//xwx

func_cb_t func_cb AT(.buf.func_cb);

const func_t tbl_func_create[] = {
//    {FUNC_CLOCK,                        func_clock_form_create},
//    {FUNC_CLOCK_PREVIEW,                func_clock_preview_form_create},
//    {FUNC_BT,                           func_bt_form_create},
//    {FUNC_CHARGE,                       func_charge_form_create},
	{FUNC_ADC_PWM_DEMO,                 func_adc_pwm_demo_form_create},
	{FUNC_PICTURE_DEMO,                 func_picture_form_create},//xwx
//	{FUNC_WT,                           func_wt_form_create},//xwx
};

const func_t tbl_func_entry[] = {
//    {FUNC_CLOCK,                        func_clock},                    //时钟表盘
//    {FUNC_CLOCK_PREVIEW,                func_clock_preview},            //时钟表盘预览
//    {FUNC_CHARGE,                       func_charge},                   //充电
    {FUNC_ADC_PWM_DEMO,                 func_adc_pwm_demo},             //ADC、PWM使用示例
    {FUNC_PICTURE_DEMO,                 func_picture_demo},             //xwx
//    {FUNC_WT,                           func_wt_demo},             //xwx
#if FUNC_BT_EN
//    {FUNC_BT,                           func_bt},
//    {FUNC_BT_RING,                      func_bt_ring},
//    {FUNC_BT_CALL,                      func_bt_call},
#endif // FUNC_BT_EN
#if FUNC_BT_DUT_EN
    {FUNC_BT_DUT,                       func_bt_dut},
#endif // FUNC_BT_DUT_EN
#if FUNC_IDLE_EN
    {FUNC_IDLE,                         func_idle},
#endif // FUNC_IDLE_EN
#if FOTA_UI_EN
    {FUNC_OTA_UI_MODE,                  func_ota_ui},
#endif
};

AT(.text.func.process)
void func_watch_bt_process(void)
{
    uint status = bt_get_disp_status();

    bt_cb.disp_status = status;

    if (bt_cb.disp_status == BT_STA_OTA) {
        sfunc_bt_ota();
    } else if (sys_cb.reject_tick) {
        if (tick_check_expire(sys_cb.reject_tick, 3000) || bt_cb.disp_status < BT_STA_INCOMING) {
            sys_cb.reject_tick = 0;
        }
#if BT_VOIP_REJECT_EN
    } else if (bt_cb.disp_status == BT_STA_INCOMING && bt_cb.call_type == CALL_TYPE_PHONE) {
#else
    } else if (bt_cb.disp_status == BT_STA_INCOMING) {
#endif
        if (func_cb.sta != FUNC_BT_RING) {
            func_cb.sta = FUNC_BT_RING;
            msg_enqueue(EVT_MSGBOX_EXIT);
        }

#if BT_VOIP_REJECT_EN
    } else if (bt_cb.disp_status >= BT_STA_OUTGOING && bt_cb.call_type == CALL_TYPE_PHONE) {
#else
    } else if (bt_cb.disp_status >= BT_STA_OUTGOING) {
#endif
        if (func_cb.sta != FUNC_BT_CALL) {
            func_cb.sta = FUNC_BT_CALL;
            msg_enqueue(EVT_MSGBOX_EXIT);
        }
    }
}

void print_info(void)
{
    static u32 ticks = 0;
    if (tick_check_expire(ticks, 5000)) {
        ticks = tick_get();
        printf("func_cb.sta[%d] bt_get_status[%d]\n", func_cb.sta, bt_get_status());

        //thread_info_printf();
    }
}

AT(.text.func.process)
void func_process(void)
{
    WDT_CLR();
    //print_info();

    //tft_bglight_frist_set_check();
    // gui 没有休眠才更新 防止客户乱改我们的唤醒流程导致卡主的问题
	#if FOTA_UI_EN
    if ((!sys_cb.gui_sleep_sta) && (func_cb.sta != FUNC_OTA_UI_MODE)) {
	#else
	if (!sys_cb.gui_sleep_sta) {
	#endif
        compo_update();                                     //更新组件
        gui_process();                                      //刷新UI
    }

#if OPUS_ENC_EN
    if (bsp_opus_is_encode()) {
        reset_sleep_delay_all();
        u8 temp_buf[80];
        if (bsp_opus_get_enc_frame(temp_buf, sizeof(temp_buf))) {
            print_r(temp_buf, sizeof(temp_buf));
        }
    }
#endif//OPUS_ENC_EN
    co_timer_pro(false);
    bsp_sensor_step_pro_isr();

//    mp3_res_process();                                 //提示音后台处理

    if (sleep_process(bt_is_sleep)) {
        bt_cb.disp_status = 0xff;
    }

#if (USE_APP_TYPE == USE_AB_APP)
    if (sys_cb.remind_tag) { //闹钟响起
        sys_cb.remind_tag = false;
        printf(">>>REMIND POP\n");
    }
    if (sys_cb.msg_tag) { //有消息弹出
        sys_cb.msg_tag = false;
        app_msg_pop_up();
        printf(">>>MSG POP\n");
    }
#endif

#if VBAT_DETECT_EN
    bsp_vbat_lpwr_process();
#endif

#if BT_BACKSTAGE_EN
    func_watch_bt_process();
#endif

    //PWRKEY模拟硬开关关机处理
    if ((PWRKEY_2_HW_PWRON) && (sys_cb.pwrdwn_hw_flag)) {
        func_cb.sta = FUNC_PWROFF;
        sys_cb.pwrdwn_hw_flag = 0;
    }

#if CHARGE_EN
    if (xcfg_cb.charge_en) {
        charge_detect(1);
    }
#endif // CHARGE_EN

#if LE_EN
    ble_app_process();
#endif

#if FOT_EN
    bsp_fot_process();
#endif

}

//根据任务名创建窗体。此处调用的创建窗体函数不要调用子任务的控制结构体
compo_form_t *func_create_form(u8 sta)
{
    printf("%s\n",__func__);
    compo_form_t *frm = NULL;
    compo_form_t *(*func_create)(void) = NULL;
    for (int i = 0; i < FUNC_CREATE_CNT; i++) {
        if (tbl_func_create[i].func_idx == sta) {
            func_create = tbl_func_create[i].func;
            frm = func_create();
            break;
        }
    }
    if (frm == NULL) {
        halt(HALT_FUNC_SORT);
    }
    return frm;

}

//获取当前任务顺序
static int func_get_order(u8 sta)
{
    int i;
    for (i=0; i<func_cb.sort_cnt; i++) {
        if (sta == func_cb.tbl_sort[i]) {
            return i;
        }
    }
    return -1;
}

//切换到上一个任务
void func_switch_prev(bool flag_auto)
{
    u16 switch_mode = flag_auto ? (FUNC_SWITCH_LR_ZOOM_RIGHT | FUNC_SWITCH_AUTO) : FUNC_SWITCH_LR_ZOOM_RIGHT;
    s8 idx = func_get_order(func_cb.sta);
    if (idx <= 0) {
        return;
    }
    u8 sta = func_cb.tbl_sort[idx - 1];
    compo_form_t *frm = func_create_form(sta);                                  //创建下一个任务的窗体
    bool res = func_switching(switch_mode, NULL);                               //切换动画
    compo_form_destroy(frm);                                                    //切换完成或取消，销毁窗体
    if (res) {
        if (sta == FUNC_CLOCK) {
            func_cb.flag_sort = false;
        }
        func_cb.sta = sta;
    }
}

//切换到下一个任务
void func_switch_next(bool flag_auto, bool flag_loop)
{
    u16 switch_mode = flag_auto ? (FUNC_SWITCH_LR_ZOOM_LEFT | FUNC_SWITCH_AUTO) : FUNC_SWITCH_LR_ZOOM_LEFT;
    u8 idx = func_get_order(func_cb.sta);
    if (idx < 0) {
        return ;
    }
    u8 sta;
    if (idx >= func_cb.sort_cnt - 1) {
        if (flag_loop) {
            sta = func_cb.tbl_sort[0];
        } else {
            return ;
        }
    } else {
        sta = func_cb.tbl_sort[idx + 1];
    }

    compo_form_t *frm = func_create_form(sta);                                  //创建下一个任务的窗体
    bool res = func_switching(switch_mode, NULL);                               //切换动画
    compo_form_destroy(frm);                                                    //切换完成或取消，销毁窗体
    if (res) {
        if (sta == FUNC_CLOCK) {
            func_cb.flag_sort = false;
        } else {
            func_cb.flag_sort = true;
        }
        func_cb.sta = sta;
    }
}


//切换
void func_switch_to(u8 sta, u16 switch_mode)
{
    compo_form_t *frm = func_create_form(sta);                          		//创建下一个任务的窗体
    bool res = func_switching(switch_mode, NULL);         						//切换动画
    compo_form_destroy(frm);                                                    //切换完成或取消，销毁窗体
    if (res) {
        func_cb.sta = sta;
    }
}

//切换回主时钟
void func_switch_to_clock(void)
{
    func_switch_to(FUNC_CLOCK, FUNC_SWITCH_LR_ZOOM_RIGHT | FUNC_SWITCH_AUTO);
    func_cb.flag_sort = false;
}


//进出表盘预览
void func_clock_preview_switch(u8 inout)
{
    printf("%s\n",__func__);
    u16 switch_mode;
    widget_icon_t *icon = NULL;
    compo_form_t *frm = NULL;
    component_t *compo = NULL;
    u8 sta;

    if (inout == 1) {
        switch_mode = FUNC_SWITCH_ZOOM_OTHER_ENTER | FUNC_SWITCH_AUTO;
        frm = func_create_form(FUNC_CLOCK);

        compo_form_t *frm_back = compo_pool_get_bottom();
        compo = compo_get_next((component_t *)frm_back->title);
        sta = FUNC_CLOCK;
        printf("exit clock preview\n");
    } else {
        switch_mode = FUNC_SWITCH_ZOOM_OTHER_EXIT | FUNC_SWITCH_AUTO;
        frm = func_create_form(FUNC_CLOCK_PREVIEW);
        compo = compo_get_next((component_t *)frm->title);
        sta = FUNC_CLOCK_PREVIEW;
        printf("enter clock preview\n");
    }

    //printf("compo 0x%x, idex %d\n", (u32)compo, sys_cb.dialplate_index);
    if (compo->type == COMPO_TYPE_ROWBOX) {
        compo_rowbox_t *rowbox = (compo_rowbox_t *)compo;
        icon = rowbox->img[IMG_MAX/2];
        //printf("in_here\n");
    } else {
        halt(HALT_GUI_COMPO_ICONLIST_TYPE);
        return;
    }

    func_switching(switch_mode, icon);             //切换动画
    compo_form_destroy(frm);                       //切换完成，销毁窗体
    func_cb.sta = sta;
}

//页面滑动回退功能
void func_backing_to(void)
{
    printf("%s\n",__func__);
    if (func_cb.sta == FUNC_BT_RING || func_cb.sta == FUNC_BT_CALL) {
        return;
    }

    u8 stack_top = task_stack_pop();

    if (!stack_top) {
        func_cb.sta = FUNC_CLOCK;                                 //异常返回表盘
        task_stack_push(func_cb.sta);
    } else {
        func_switch_to(stack_top, FUNC_SWITCH_LR_ZOOM_RIGHT);   //返回上一个界面
    }

    if (func_cb.sta != stack_top) {                             //如果页面没切换需要重新入栈
        task_stack_push(func_cb.sta);
    }
}

//页面按键回退功能
void func_back_to(void)
{
     printf("%s\n",__func__);
    u8 stack_top = task_stack_pop();

    if (!stack_top) {
        func_cb.sta = FUNC_CLOCK;                                 //异常返回表盘
        task_stack_push(func_cb.sta);
    } else {
        func_switch_to(stack_top, FUNC_SWITCH_LR_ZOOM_RIGHT | FUNC_SWITCH_AUTO);    //返回上一个界面
    }
}

//页面直接回退,无动画效果
u8 func_directly_back_to(void)
{
    u8 stack_top = task_stack_pop();

    if (!stack_top) {
        stack_top = FUNC_CLOCK;                                 //异常返回表盘
    }
    func_cb.sta = stack_top;

    return stack_top;
}

void evt_message(size_msg_t msg)
{
    switch (msg) {
        case EVT_READY_EXCHANGE_MTU:
            ble_exchange_mtu_request();
            break;

#if BT_CONNECT_REQ_FROM_WATCH_EN
        case EVT_BT_CONNECT_ONCE:
            bt_connect(1);
            break;
#endif

        case EVT_HFP_SET_VOL:
            if(sys_cb.incall_flag & INCALL_FLAG_SCO){
                bsp_change_volume(bsp_bt_get_hfp_vol(sys_cb.hfp_vol));
                dac_fade_in();
                printf("HFP SET VOL: %d\n", sys_cb.hfp_vol);
            }
            break;

        case EVT_A2DP_SET_VOL:
            if ((sys_cb.incall_flag & INCALL_FLAG_SCO) == 0) {
                printf("A2DP SET VOL: %d\n", sys_cb.vol);
                bsp_change_volume(sys_cb.vol);
                param_sys_vol_write();
                sys_cb.cm_times = 0;
                sys_cb.cm_vol_change = 1;
                if (bt_cb.music_playing) {
                    dac_fade_in();
                }
            }
            break;

        case EVT_A2DP_MUSIC_PLAY:
            if (!sbc_is_bypass()) {
                printf("EVT_A2DP_MUSIC_PLAY\n");
                dac_fade_in();                  //淡入前会先解MUTE
            }
            bt_cb.music_playing = true;
            break;

        case EVT_A2DP_MUSIC_STOP:
            if (!sbc_is_bypass()) {
                printf("EVT_A2DP_MUSIC_STOP\n");
                dac_fade_out();                 //淡出完成会自动MUTE功放
            }
            bt_cb.music_playing = false;
            break;

        case EVT_UDE_SET_VOL:
            bsp_change_volume(sys_cb.vol);
//            gui_box_show_vol();
            param_sys_vol_write();
            sys_cb.cm_times = 0;
            sys_cb.cm_vol_change = 1;
            break;

        case EVT_BT_SCAN_START:
            if (bt_get_status() < BT_STA_SCANNING) {
                bt_scan_enable();
            }
            break;
#if EQ_DBG_IN_UART || EQ_DBG_IN_SPP
        case EVT_ONLINE_SET_EQ:
            eq_parse_cmd();
            break;
#endif

#if EQ_MODE_EN
        case EVT_BT_SET_EQ:
            music_set_eq_by_num(sys_cb.eq_mode);
            break;
#endif

#if BT_SCO_APP_DBG_EN
        case EVT_SCO_DBG_COMM_RSP:
        case EVT_SCO_DBG_TLV_RSP:
        case EVT_SCO_DBG_NOTIFY:
            sco_app_msg_deal(msg);
            break;
#endif // BT_SCO_APP_DBG_EN
    }
}

//func common message process
void func_message(size_msg_t msg)
{
    switch (msg) {
    case KU_LEFT:
//        func_cb.sta = FUNC_ADC_PWM_DEMO;    //跳转ADC、PWM示例功能

        break;

    case MSG_CTP_SHORT_LEFT:
        if (func_cb.sta == FUNC_CLOCK || func_cb.flag_sort) {
            func_switch_next(false, true);                    //切到下一个任务
        }
        break;

    case MSG_CTP_SHORT_RIGHT:
        if (func_cb.flag_sort){
            func_switch_prev(false);                    //切到上一个任务
        } else /*if (ctp_get_sxy().x <= 32)*/ {
            func_backing_to();							//右滑缓慢退出任务
        }
        break;

    case MSG_CTP_COVER:
        sys_cb.sleep_delay = 1; //100ms后进入休眠
        break;

    case MSG_QDEC_FORWARD:
        if (func_cb.sta == FUNC_CLOCK || func_cb.flag_sort) {
            msg_queue_detach(MSG_QDEC_FORWARD, 0);  //防止不停滚动
            func_switch_next(true, true);                     //切到下一个任务
        }
        break;

    case MSG_QDEC_BACKWARD:
        if (func_cb.sta == FUNC_CLOCK || func_cb.flag_sort) {
            msg_queue_detach(MSG_QDEC_BACKWARD, 0);
            func_switch_prev(true);                     //切到下一个任务
        }
        break;

    case KU_BACK:
        if (func_cb.flag_sort) {
            func_switch_to_clock();                     //切换回主时钟
        } else {
            func_back_to();								//直接退出任务
        }
        break;

#if SOFT_POWER_ON_OFF
        case KLH_BACK:
        case KLH_LEFT:
        case KLH_RIGHT:
            func_cb.sta = FUNC_PWROFF;
            break;
#endif

        case KU_MODE:
            func_cb.sta = FUNC_NULL;
            break;

        case KL_LEFT:
        //case KL_RIGHT:
        case KL_BACK:   //堆栈后台
            break;


//        case KU_LEFT:
//            ble_bt_connect();               //ios一键双连测试
//            printf("send sm req\n");
//            break;

//#if EQ_MODE_EN
//        case KU_EQ:
//            sys_set_eq();
//            break;
//#endif // EQ_MODE_EN
//
//        case KU_MUTE:
//            if (sys_cb.mute) {
//                bsp_sys_unmute();
//            } else {
//                bsp_sys_mute();
//            }
//            break;
//
        case MSG_SYS_500MS:
            break;

        case MSG_SYS_1S:
#if BT_HFP_BAT_REPORT_EN
            bt_hfp_report_bat();
#endif
            break;

        case EVT_WATCH_SET_COVER:
            break;

        case EVT_WATCH_MSG_POP_UP:
             //app_ab_msg_pop_up();

        default:
            evt_message(msg);
            break;
    }
    //调节音量，3秒后写入flash
    if ((sys_cb.cm_vol_change) && (sys_cb.cm_times >= 6)) {
        sys_cb.cm_vol_change = 0;
        cm_sync();
    }
}

///进入一个功能的总入口
AT(.text.func)
void func_enter(void)
{
    //检查Func Heap
    u32 heap_size = func_heap_get_free_size();
    if (heap_size != HEAP_FUNC_SIZE) {
        TRACE("Func heap leak (%d -> %d): %d\n", func_cb.last, func_cb.sta, heap_size);
        halt(HALT_FUNC_HEAP);
    }

//    gui_box_clear();
    param_sync();
    reset_sleep_delay_all();
    reset_pwroff_delay();
    func_cb.mp3_res_play = NULL;
    func_cb.set_vol_callback = NULL;
//    bsp_clr_mute_sta();
//    sys_cb.voice_evt_brk_en = 1;    //播放提示音时，快速响应事件。
    AMPLIFIER_SEL_D();
}

AT(.text.func)
void func_exit(void)
{
    //销毁窗体
    if (func_cb.frm_main != NULL) {
        compo_form_destroy(func_cb.frm_main);
    }
    //释放FUNC控制结构体
    if (func_cb.f_cb != NULL) {
        func_free(func_cb.f_cb);
    }
    func_cb.frm_main = NULL;
    func_cb.f_cb = NULL;
}

AT(.text.func)
void func_run(void)
{
    void (*func_entry)(void) = NULL;
    printf("%s\n", __func__);
    extern char ver_id[];
    printf("%s\n", ver_id);
    memset(func_cb.tbl_sort, 0, sizeof(func_cb.tbl_sort));
    func_cb.tbl_sort[0] = FUNC_CLOCK;
    func_cb.tbl_sort[1] = FUNC_BT;
    func_cb.tbl_sort[2] = FUNC_ADC_PWM_DEMO;
    func_cb.tbl_sort[3] = FUNC_CHARGE;
    func_cb.tbl_sort[4] = FUNC_PICTURE_DEMO;
    func_cb.sort_cnt = 4;
    func_cb.sta =FUNC_PICTURE_DEMO;// FUNC_PICTURE_DEMO;
    task_stack_init();  //任务堆栈
    for (;;) {
        func_enter();
        for (int i = 0; i < FUNC_ENTRY_CNT; i++) {
            if (tbl_func_entry[i].func_idx == func_cb.sta) {
                printf("%s\n",__func__);
                task_stack_push(func_cb.sta);
                func_entry = tbl_func_entry[i].func;
                func_entry();
                break;
            }
        }
        if (func_cb.sta == FUNC_PWROFF) {
//            func_pwroff(1);
        }
        func_exit();
    }
}
