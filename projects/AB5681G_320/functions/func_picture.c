#include "include.h"
#include "func.h"
#include "func_picture.h"
#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif
#include "../wt/wt_app/wt_app_uart.h"


enum{
    PIC_ID1 = 1,
    PIC_ID2,
    PIC_ID3,
    PIC_ID4,
    PIC_ID5,
    PIC_ID6,
    PIC_ID7,
    PIC_ID8,
};
typedef struct f_picture_demo_t {

}f_picture_demo_t;


compo_form_t *func_picture_form_create(void)
{
    printf("%s\n",__func__);
    compo_form_t* frm = compo_form_create(true);
//    compo_animation_t* ani = NULL;
//    ani=compo_animation_create(frm,UI_BUF_WT_1_BIN);
//    compo_animation_set_pos(ani,GUI_SCREEN_WIDTH/2,GUI_SCREEN_HEIGHT/2);
//    compo_animation_set_radix(ani,24);
//    compo_animation_set_interval(ani,5);
    return frm;
}



static void func_picture_process(void)
{
    func_process();
}

static void func_picture_message(size_msg_t msg)
{
//    func_message(msg);
    static u8 dx = 1;
    if(msg==KU_LEFT)
    {
        printf("%s\n",__func__);
        dx+=1;
        compo_animation_t* animation = compo_getobj_byid(PIC_ID1);
        compo_animation_set_interval(animation,dx);
        if(dx>=5) dx=1;
    }
}

static void func_picture_enter(void)
{
    func_cb.f_cb = func_zalloc(sizeof(f_picture_demo_t));
//    func_cb.frm_main = func_picture_form_create();

}

static void func_picture_exit(void)
{
}

void func_picture_demo(void)
{
    int i =0;
    printf("%s\n", __func__);
//    LCD_BL_EN();
    func_picture_enter();
    wt_app_uart_init();
    printf("func_cb.sta:%d\n",func_cb.sta);
    while (func_cb.sta == FUNC_PICTURE_DEMO) {

        func_picture_process();

        func_picture_message(msg_dequeue());

        wt_app_uart_scan();
        delay_ms(1);
    }
    func_picture_exit();
}
