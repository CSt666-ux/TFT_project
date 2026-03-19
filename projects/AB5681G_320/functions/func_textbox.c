//#include "include.h"
//#include "func.h"
//#if TRACE_EN
//#define TRACE(...)              printf(__VA_ARGS__)
//#else
//#define TRACE(...)
//#endif
//
//AT(.com_text.timer)
//void text_callback(void)
//{
//
//    compo_cb.rtc_update = true;
//    os_gui_draw();
//}
//
//enum{
//    TEXT_ID1 = 1,
//    TEXT_ID2,
//    TEXT_ID3,
//    TEXT_ID4,
//    TEXT_ID5,
//    TEXT_ID6,
//    TEXT_ID7,
//    TEXT_ID8,
//};
//typedef struct f_text_demo_t {
//
//}f_text_demo_t;
//
//
//compo_form_t* func_text_form_create(void)
//{
//    printf("%s\n",__func__);
//    //创建窗口
//    compo_form_t* frm = compo_form_create(true);
//    //BLK
//    compo_shape_t *BLK = compo_shape_create(frm,COMPO_SHAPE_TYPE_RECTANGLE);
//    compo_setid(BLK,TEXT_ID1);
//    compo_shape_set_location(BLK,120,160,240,320);
//    compo_shape_set_color(BLK,COLOR_WHITE);
//
//    //文本框
//    compo_textbox_t *txt = compo_textbox_create(frm,119);
//    compo_setid(txt,TEXT_ID2);
//    compo_textbox_set_font(txt,0);
//    compo_textbox_set_forecolor(txt,COLOR_BLACK);
//    compo_textbox_set_location(txt,120,140,240,210);
//    compo_textbox_set_multiline(txt,true);
//    //男女声
//    txt = compo_textbox_create(frm,4);
//    compo_setid(txt,TEXT_ID3);
//    compo_textbox_set_font(txt,0);//UI_BUF_0FONT_FONT_WT_BIN);
//    compo_textbox_set_forecolor(txt,COLOR_BLACK);
//    compo_textbox_set_location(txt,120,261,60,30);
//    //速度
//    txt = compo_textbox_create(frm,5);
//    compo_setid(txt,TEXT_ID4);
//    compo_textbox_set_font(txt,0);//UI_BUF_0FONT_FONT_WT_BIN);
//    compo_textbox_set_forecolor(txt,COLOR_BLACK);
//    compo_textbox_set_location(txt,58,297,112,30);
//    //音量
//    txt = compo_textbox_create(frm,5);
//    compo_setid(txt,TEXT_ID5);
//    compo_textbox_set_font(txt,0);//UI_BUF_0FONT_FONT_WT_BIN);
//    compo_textbox_set_forecolor(txt,COLOR_BLACK);
//    compo_textbox_set_location(txt,178,297,112,30);
//    compo_textbox_set_direction(txt,true);
//
//}
//
//void test(void)
//{
//    if(compo_cb.rtc_update)
//    {
//        static u8 tt[50] ={0};
//        static u8 nn =0 ;
//        static u8* sound=NULL;
//        if(nn)
//        {
//            nn=0;
//            sound = "男声";
//        }
//        else
//        {
//            nn=1;
//            sound = "女声";
//        }
//        u8 t1[2]="1";
//        strcat(tt,t1);
//        compo_textbox_t *txt = compo_getobj_byid(TEXT_ID2);
//        compo_textbox_set(txt,tt);
//        txt = compo_getobj_byid(TEXT_ID3);
//        compo_textbox_set(txt,sound);
//        txt = compo_getobj_byid(TEXT_ID4);
//        compo_textbox_set(txt,"速度:1");
//        txt = compo_getobj_byid(TEXT_ID5);
//        compo_textbox_set(txt,"音量:1");
//
//        func_cb.mp3_res_play = func_bt_mp3_res_play;
//
//
//    }
//
//}
//
//static void func_text_process(void)
//{
//    func_process();
//}
//
//static void func_text_message(size_msg_t msg)
//{
//
//}
//
//static void func_text_enter(void)
//{
//    func_cb.f_cb = func_zalloc(sizeof(f_text_demo_t));
//    func_cb.frm_main = func_text_form_create();
//    bsp_hw_timer_set(HW_TIMER2,16000,text_callback);
//}
//
//static void func_text_exit(void)
//{
//}
//
//void func_text_demo(void)
//{
//    int i =0;
//    printf("%s\n", __func__);
//    func_text_enter();
//    while (func_cb.sta == FUNC_TEXT_DEMO) {
//        test();
//        func_text_process();
//        func_text_message(msg_dequeue());
//
//        delay_ms(2000);
//    }
//    func_text_exit();
//}
