#include "include.h"
#include "func.h"
#include "wt_app_uart.h"
//#include "wt_ascii.h"

#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif


compo_textbox_t *txt=NULL;
compo_animation_t*animation=NULL;
u8 dis_sound[10] = "音量:8";
u8 dis_speed[10] = "速度:1";
u8 dis_voice[10] = "男声";
u8 dis_input[45] = {0};
u8 value_buff[45]={0};
u16 id;

enum{
    TFT_FIRST_DIS=0,
    OPERATION_PAGE=1,
    OPERATION_PLAY,
    PLAYING,
    PLAYING_PAUSE,
};
enum WT_ID_INDEX{
    WT_ID_BLK = 1,
    WT_ID_VOICE_TYPE,
    WT_ID_VOL,
    WT_ID_SPEED,
    WT_ID_ANIMATION,
    WT_ID_WEL,
    WT_ID1,
};

typedef struct f_wt_demo_t {

}f_wt_demo_t;

typedef struct func_wt_info{
    u8 first_power_display;//第一次上电显示welcome的标志
    u8 work_status;//[0] 1进行页面操作显示  2:进行播放操作 3：当前图像播放完成
    u8 time_cnt;
    u8 data_cnt;//输入数据的个数
    u8 data_cnt1;//
    u8 pic_change; //一个完整的动作由四个动图组成
    u8 transition_finish;
    u8 play_complete;//视屏播放完成
    u8 msg;
    u8 tft_update;//动画刷新
    u8 play_speed;//播放速度
    u8 mirror;//镜像
    u8 loop_cmd;

}func_wt_info;

func_wt_info wt_info={
    .first_power_display = 0,
    .work_status = TFT_FIRST_DIS,
    .time_cnt = 0,
    .msg = 0xff,
    .tft_update = 0,
    .data_cnt = 0,
    .data_cnt1 = 0,
    .play_complete = 0,
    .pic_change = 0,
    .transition_finish = 0,
    .play_speed = 5,
    .mirror = 0,
    .loop_cmd = 0,
};

/*******************************************
              定时器回调函数
********************************************/
AT(.com_text.timer)
void wt_callback(void)
{
    wt_info.time_cnt++;

    if(wt_info.work_status != PLAYING || wt_info.work_status == PLAYING_PAUSE) wt_info.tft_update = 0;
    if(wt_info.work_status==PLAYING)
    {

        if((animation->index+1)==animation->radix)
        {
            wt_info.work_status = OPERATION_PLAY;
            wt_info.play_complete = 1;
            animation->index = 0;
        }
    }

    compo_cb.rtc_update = wt_info.tft_update;
    os_gui_draw();

}


/*******************************************
            创建窗体与组件
********************************************/
compo_form_t* func_wt_form_create(void)
{
    printf("%s\n",__func__);
    //创建窗口 - 参数false表示不带标题栏
    compo_form_t* frm = compo_form_create(false);

    //创建黑色背景
    compo_shape_t *BLK = compo_shape_create(frm, COMPO_SHAPE_TYPE_RECTANGLE);
    compo_setid(BLK, WT_ID_BLK);
    compo_shape_set_location(BLK, 180, 180, 360, 360);
    compo_shape_set_color(BLK, COLOR_BLACK);

    // //创建文本框 - 显示"测试文字"
    // txt = compo_textbox_create(frm, 100);
    // compo_textbox_set_font(txt, UI_BUF_FONT_SYS);
    // compo_textbox_set_forecolor(txt, COLOR_GREEN);
    // compo_textbox_set_location(txt, 200, 200, 120, 40);
    // compo_textbox_set(txt, "测试");

    //创建圆弧组件 - 显示一个圆环
    compo_arc_t *arc = compo_arc_create(frm);
    compo_arc_set_location(arc, 120, 120, 100, 100);  // 位置和大小
    compo_arc_set_width(arc, 20);  // 圆弧宽度
    compo_arc_set_rotation(arc, 0);  // 旋转角度
    compo_arc_set_angles(arc, 0, 3600);  // 0-360度 (整圆)
    compo_arc_set_value(arc, 1000);  // 填满整个圆
    compo_arc_set_color(arc, COLOR_BLUE, COLOR_GRAY);  // 前景蓝色，背景灰色

    compo_arc_t *arc2 = compo_arc_create(frm);
    compo_arc_set_location(arc2, 170, 120, 100, 100);  // 位置和大小
    compo_arc_set_width(arc2, 20);  // 圆弧宽度
    compo_arc_set_rotation(arc2, 0);  // 旋转角度
    compo_arc_set_angles(arc2, 0, 3600);  // 0-360度 (整圆)
    compo_arc_set_value(arc2, 1000);  // 填满整个圆
    compo_arc_set_color(arc2, COLOR_BLUE, COLOR_GRAY);  // 前景蓝色，背景灰色


    compo_arc_t *arc3 = compo_arc_create(frm);
    compo_arc_set_location(arc3, 220, 120, 100, 100);  // 位置和大小
    compo_arc_set_width(arc3, 20);  // 圆弧宽度
    compo_arc_set_rotation(arc3, 0);  // 旋转角度
    compo_arc_set_angles(arc3, 0, 3600);  // 0-360度 (整圆)
    compo_arc_set_value(arc3, 1000);  // 填满整个圆
    compo_arc_set_color(arc3, COLOR_BLUE, COLOR_GRAY);  // 前景蓝色，背景灰色



    //创建文本框 - 显示"测试文字"
    txt = compo_textbox_create(frm, 100);
    compo_textbox_set_font(txt, UI_BUF_FONT_SYS);
    compo_textbox_set_forecolor(txt, COLOR_GREEN);
    compo_textbox_set_location(txt, 200, 200, 120, 40);
    compo_textbox_set(txt, "你好靓仔");

    printf("form create ok\n");
    return frm;
}
    // u16 w=15,h=50,id=WT_ID1;
    // for(u8 i=0 ;i<5; i++)
    // {
    //     for(u8 j=0; j<8 ; j++)
    //     {
    //         txt = compo_textbox_create(frm,1);
    //         compo_setid(txt,id);
    //         compo_textbox_set_font(txt,0);
    //         compo_textbox_set_forecolor(txt,COLOR_BLACK);
    //         compo_textbox_set_multiline(txt,true);
    //         compo_textbox_set_location(txt,w+30*j,h,30,30);
    //         id++;
    //     }
    //     h+=35;
    // }
    // txt = compo_textbox_create(frm,8);
    // compo_setid(txt,WT_ID_WEL);
    // compo_textbox_set_font(txt,0);
    // compo_textbox_set_forecolor(txt,COLOR_BLACK);
    // compo_textbox_set_multiline(txt,true);
    //男女声文本组件
//    txt = compo_textbox_create(frm,4);
//    compo_setid(txt,WT_ID_VOICE_TYPE);
//    compo_textbox_set_font(txt,0);//UI_BUF_0FONT_FONT_WT_BIN);
//    compo_textbox_set_forecolor(txt,COLOR_BLACK);
//    compo_textbox_set_location(txt,120,261,60,30);

//     //音量文本组件
//     txt = compo_textbox_create(frm,5);
//     compo_setid(txt,WT_ID_VOL);
//     compo_textbox_set_font(txt,0);//UI_BUF_0FONT_FONT_WT_BIN);
//     compo_textbox_set_forecolor(txt,COLOR_BLACK);
//     compo_textbox_set_location(txt,178,297,112,30);
//     //速度文本组件
//     txt = compo_textbox_create(frm,5);
//     compo_setid(txt,WT_ID_SPEED);
//     compo_textbox_set_font(txt,0);//UI_BUF_0FONT_FONT_WT_BIN);
//     compo_textbox_set_forecolor(txt,COLOR_BLACK);
//     compo_textbox_set_location(txt,58,297,112,30);


//     //动图组件
//     animation = compo_animation_create(frm,UI_BUF_WT_10_BIN);
//     compo_setid(animation,WT_ID_ANIMATION);
//     compo_animation_set_pos(animation,GUI_SCREEN_CENTER_X,GUI_SCREEN_CENTER_Y);
// //    compo_animation_set_size(animation,240,320);
//     compo_animation_set_visible(animation,false);


//     return frm;
// }
void test_()
{
//    u16 id=WT_ID1;
//    for(u8 i=0 ;i<5; i++)
//    {
//        for(u8 j=0; j<8 ; j++)
//        {
//            txt = compo_getobj_byid(id);
//            if(i%2)
//                compo_textbox_set(txt,".");
//            else
//                compo_textbox_set(txt,"1");
//            id++;
//        }
//    }
    animation = compo_getobj_byid(WT_ID_ANIMATION);



//    compo_animation_set(animation,UI_BUF_WT_1_BIN);
//    compo_animation_set(animation,UI_BUF_WT_2_BIN);
//    compo_animation_set(animation,UI_BUF_WT_3_BIN);
//     compo_animation_set_visible(animation,true);
//     compo_animation_set_radix(animation,12);//118
//     compo_animation_set_interval(animation,wt_info.play_speed);
//    compo_animation_set(animation,UI_BUF_WT_4_BIN);

}
/*******************************************
                显示信息界面
********************************************/
// void OPERATION_PAGE_DIS(bool status)
// {
//     wt_info.tft_update = 1;
//     txt = compo_getobj_byid(WT_ID_WEL);
//     compo_textbox_set_visible(txt,false);
//     compo_animation_set_visible(animation,false);
//     id=WT_ID1;
//     for(u8 i=0 ;i<40; i++)
//     {
//         txt = compo_getobj_byid(id);
//         compo_textbox_set(txt,&dis_input[i]);
//         compo_textbox_set_visible(txt,status);
//         id++;
//     }

// //    txt = compo_getobj_byid(WT_ID_VOICE_TYPE);
// //    compo_textbox_set(txt,dis_voice);

//     txt = compo_getobj_byid(WT_ID_VOL);
//     compo_textbox_set(txt,dis_sound);
//     compo_textbox_set_visible(txt,status);

//     txt = compo_getobj_byid(WT_ID_SPEED);
//     compo_textbox_set(txt,dis_speed);
//     compo_textbox_set_visible(txt,status);
// }
// /*******************************************
//               上电显示WELCOME
// ********************************************/
// void TFT_FIRST_POWER_DISPLAY(void)
// {
//     if(wt_info.work_status) return;

//     if(wt_info.first_power_display == 0)
//     {
//         wt_info.first_power_display = 1;
//         wt_info.tft_update = 1;
//         wt_info.time_cnt = 0;
//         txt = compo_getobj_byid(WT_ID_WEL);
//         compo_textbox_set_location(txt,120,160,240,30);
//         compo_textbox_set(txt,"WELCOME");

//     }
//     else if(wt_info.first_power_display == 1)
//     {
//         wt_info.time_cnt > 150 ? wt_info.first_power_display = 2 : 1;
//     }
//     else if(wt_info.first_power_display == 2)
//     {
//         wt_info.first_power_display = 3;
//         wt_info.work_status = OPERATION_PAGE;
//         OPERATION_PAGE_DIS(1);
//     }
// }


// //
// void wt_process(void)
// {


//     if(wt_info.work_status == TFT_FIRST_DIS)
//     {
//         memset(value_buff,0,sizeof(value_buff));
//         return;
//     }


//     switch(value_buff[0]){
//         case 1:
// //            printf(">>data_cnt:%d\n",wt_info.data_cnt);
// //            if(wt_info.work_status == PLAYING || wt_info.work_status == PLAYING_PAUSE)
// //            {
// //                printf(">>cur playing,stop play\n");
// //                wt_info.pic_change=0;
// //                wt_info.data_cnt=0;
// //                wt_info.data_cnt1=0;
// //                wt_info.transition_finish = 0;
// //                wt_info.work_status = OPERATION_PAGE;
// //                compo_animation_set_visible(animation,false);
// //                memset(dis_input,0,sizeof(dis_input));
// //                OPERATION_PAGE_DIS(1);
// //            }
//             if(wt_info.work_status!=OPERATION_PAGE&&wt_info.data_cnt>40)
//                 break;
//             if(wt_info.loop_cmd)
//             {
//                 wt_info.loop_cmd = 0;
//                 wt_info.data_cnt=0;
//                 memset(dis_input,0,sizeof(dis_input));
//             }
//             wt_info.tft_update = 1;
//             if(value_buff[2]=='9')
//                 dis_input[wt_info.data_cnt]='.';
//             else
//                 dis_input[wt_info.data_cnt]=value_buff[2];
//     //                strcat(dis_input,value_buff[2]);
//             wt_info.data_cnt++;
//             id=WT_ID1;
//             for(u8 i=0 ;i<40; i++)
//             {
//                 txt = compo_getobj_byid(id);
//                 compo_textbox_set(txt,&dis_input[i]);
//                 id++;
//             }
//             send_at_ok();
//             break;
//         case 2://视频速度

// //            wt_info.play_speed = wt_info.play_speed >15 ? 5 : wt_info.play_speed + 5;
//             wt_info.play_speed = (value_buff[2]-'0'-1)*2+5;
//             dis_speed[7]=value_buff[2];
//             printf(">>speed:%d\n",wt_info.play_speed);
//             txt = compo_getobj_byid(WT_ID_SPEED);
//             compo_textbox_set(txt,dis_speed);
//             if(wt_info.work_status == OPERATION_PAGE)
//             {
//                 compo_animation_set_interval(animation,wt_info.play_speed);
//             }

//             uart_reply("PLAYSPEED",&value_buff[2]);
//             break;
//         case 3:
//             break;
//         case 4://播放状态
//             if(value_buff[2]=='1')
//             {
//                 wt_info.tft_update = wt_info.work_status == PLAYING_PAUSE ? 1 : 0;
//                 wt_info.work_status = wt_info.work_status == PLAYING_PAUSE ? PLAYING : OPERATION_PLAY;
//                 printf("update:%d\n",wt_info.tft_update);
//             }
//             else if(value_buff[2]=='2')
//             {
//                 wt_info.work_status = PLAYING_PAUSE;
//             }
//             else if(value_buff[2]=='0')
//             {
//                 if(wt_info.work_status == PLAYING || wt_info.work_status == PLAYING_PAUSE)
//                 {
//                     printf(">>cur playing,stop play\n");
//                     wt_info.pic_change=0;
//                     wt_info.data_cnt=0;
//                     wt_info.data_cnt1=0;
//                     wt_info.transition_finish = 0;
//                     wt_info.work_status = OPERATION_PAGE;
// //                    compo_animation_set_visible(animation,false);
//                     memset(dis_input,0,sizeof(dis_input));
//                     OPERATION_PAGE_DIS(1);
//                 }
//             }
//             printf(">>work_status:%d\n",wt_info.work_status);
//             uart_reply("PLAYSTATE",&value_buff[2]);
//             break;
//         case 5://循环播放
//             wt_info.loop_cmd = 1;
//             memset(dis_input,0,sizeof(dis_input));
//             memcpy(dis_input,value_buff+2,value_buff[1]);
//             wt_info.data_cnt = value_buff[1];
//             printf(">>dis:%s\n>>cnt:%d\n",dis_input,wt_info.data_cnt);

//             wt_info.pic_change=0;
//             wt_info.data_cnt1=0;
//             wt_info.transition_finish = 0;
// //            wt_info.work_status = OPERATION_PLAY;
//             OPERATION_PAGE_DIS(1);
//             break;
//         case 6://显示音量
//             dis_sound[7]=value_buff[2];
//             txt = compo_getobj_byid(WT_ID_VOL);
//             compo_textbox_set(txt,dis_sound);
//             uart_reply("PLAYVOL",&value_buff[2]);
//             break;
//         case 7://男声女声
// //            if(value_buff[1]=='1')
// //            {
// //                memset(dis_voice,0,sizeof(dis_voice));
// //                strcat(dis_voice,"男声");
// //                printf(">> 1：%s\n",dis_voice);
// //            }
// //            else
// //            {
// //                memset(dis_voice,0,sizeof(dis_voice));
// //                strcat(dis_voice,"女声");
// //                printf(">> 0：%s\n",dis_voice);
// //            }
// //            txt = compo_getobj_byid(WT_ID_VOICE_TYPE);
// //            compo_textbox_set(txt,dis_voice);
//             break;
//         case 8:
//             wt_info.mirror = value_buff[2]-'0';
//             break;
//         default:
//             break;
//     }
//     value_buff[0]=0;
//     memset(value_buff,0,sizeof(value_buff));

// }
// void play_media(void)
// {
// //    printf(">>%s\n",__func__);
// //    printf(">>--%d--\n",wt_info.data_cnt1);
// //    printf(">>--%d--\n",wt_info.data_cnt);
// //    printf(">>%c\n",dis_input[wt_info.data_cnt1]);

//     if(!wt_info.transition_finish)
//     {

//          switch(wt_info.pic_change)
//         {
//             case 0:
//                 compo_animation_set(animation,UI_BUF_WT_10_BIN);
//                 break;
//             case 1:
//                 compo_animation_set(animation,UI_BUF_WT_9_BIN);
//                 break;
//             case 2:
//                 compo_animation_set(animation,UI_BUF_WT_11_BIN);
//                 wt_info.transition_finish = 1;
//                 break;
//             default:
//                 break;
//         }
//         wt_info.pic_change != 2 ? wt_info.pic_change++:(wt_info.pic_change=0);
//     }
//     else
//     {
//         switch(dis_input[wt_info.data_cnt1])
//         {
//             case '0':
//                 compo_animation_set(animation,UI_BUF_WT_0_BIN);
//                 break;
//             case '1':
//                 compo_animation_set(animation,UI_BUF_WT_1_BIN);
//                 break;
//             case '2':
//                 compo_animation_set(animation,UI_BUF_WT_2_BIN);
//                 break;
//             case '3':
//                 compo_animation_set(animation,UI_BUF_WT_3_BIN);
//                 break;
//             case '4':
//                 compo_animation_set(animation,UI_BUF_WT_4_BIN);
//                 break;
//             case '5':
//                 compo_animation_set(animation,UI_BUF_WT_5_BIN);
//                 break;
//             case '6':
//                 compo_animation_set(animation,UI_BUF_WT_6_BIN);
//                 break;
//             case '7':
//                 compo_animation_set(animation,UI_BUF_WT_7_BIN);
//                 break;
//             case '8':
//                 compo_animation_set(animation,UI_BUF_WT_8_BIN);
//                 break;
//             case '.':
//                 compo_animation_set(animation,UI_BUF_WT_9_BIN);
//                 break;
//         }
//         wt_info.data_cnt1++;
//     }

// }
// void play_media_mirror(void)
// {
//     printf("play_media_mirror");
//     if(!wt_info.transition_finish)
//     {

//          switch(wt_info.pic_change)
//         {
//             case 0:
//                 compo_animation_set(animation,UI_BUF_WT_30_BIN);
//                 break;
//             case 1:
//                 compo_animation_set(animation,UI_BUF_WT_29_BIN);
//                 break;
//             case 2:
//                 compo_animation_set(animation,UI_BUF_WT_31_BIN);
//                 wt_info.transition_finish = 1;
//                 break;
//             default:
//                 break;
//         }
//         wt_info.pic_change != 2 ? wt_info.pic_change++:(wt_info.pic_change=0);
//     }
//     else
//     {
//         switch(dis_input[wt_info.data_cnt1])
//         {
//             case '0':
//                 compo_animation_set(animation,UI_BUF_WT_20_BIN);
//                 break;
//             case '1':
//                 compo_animation_set(animation,UI_BUF_WT_21_BIN);
//                 break;
//             case '2':
//                 compo_animation_set(animation,UI_BUF_WT_22_BIN);
//                 break;
//             case '3':
//                 compo_animation_set(animation,UI_BUF_WT_23_BIN);
//                 break;
//             case '4':
//                 compo_animation_set(animation,UI_BUF_WT_24_BIN);
//                 break;
//             case '5':
//                 compo_animation_set(animation,UI_BUF_WT_25_BIN);
//                 break;
//             case '6':
//                 compo_animation_set(animation,UI_BUF_WT_26_BIN);
//                 break;
//             case '7':
//                 compo_animation_set(animation,UI_BUF_WT_27_BIN);
//                 break;
//             case '8':
//                 compo_animation_set(animation,UI_BUF_WT_28_BIN);
//                 break;
//             case '.':
//                 compo_animation_set(animation,UI_BUF_WT_29_BIN);
//                 break;
//         }
//         wt_info.data_cnt1++;
//     }


// }
// void play_process(void)
// {
//     static u8 speed = 0;
//     if(wt_info.work_status != OPERATION_PLAY) return;
//     wt_info.loop_cmd = 0;
//     OPERATION_PAGE_DIS(0);
//     if(wt_info.play_complete)
//     {
//         printf(">>---play_complete---\n");
//         wt_info.play_complete = 0;
//         if(speed!=wt_info.play_speed)
//         {
//             speed = wt_info.play_speed;
//             compo_animation_set_interval(animation,wt_info.play_speed);
//         }

//         if(wt_info.transition_finish && wt_info.data_cnt1<wt_info.data_cnt)
//         {
//             uart_reply("PLAY_COMP","1");
//             delay_ms(10);
//         }
//         if(wt_info.data_cnt1==wt_info.data_cnt)
//         {
//             wt_info.data_cnt1=0;
//             wt_info.transition_finish=0;
//             return;
//         }
//     }
//     if(wt_info.data_cnt != wt_info.data_cnt1)
//     {
//         animation = compo_getobj_byid(WT_ID_ANIMATION);

//         if(!wt_info.mirror)
//         {
//             play_media();
//         }
//         else
//         {
//             play_media_mirror();
//         }


//         wt_info.tft_update = 1;
//         wt_info.work_status=PLAYING;
//         compo_animation_set_visible(animation,true);
//         compo_animation_set_radix(animation,24);//118
//         compo_animation_set_interval(animation,wt_info.play_speed);
//     }



// }

// static void func_wt_process(void)
// {
//     func_process();
// //    compo_update();                                     //更新组件
// //    gui_process();
// }

// static void func_wt_message(size_msg_t msg)
// {

// }

// static void func_wt_enter(void)
// {
//     func_cb.f_cb = func_zalloc(sizeof(f_wt_demo_t));
//     func_cb.frm_main = func_wt_form_create();
//     bsp_hw_timer_set(HW_TIMER2,16000,wt_callback);
//     wt_uart_init(value_buff);

// }

// static void func_wt_exit(void)
// {
// }


// void func_wt_demo(void)
// {
//     printf("%s\n", __func__);
//     func_wt_enter();
// //    test_();
//     while (func_cb.sta == FUNC_WT) {
//         TFT_FIRST_POWER_DISPLAY();
//         wt_process();
//         play_process();
//         wt_uart_scan();
//         func_wt_process();
//         func_wt_message(msg_dequeue());
//         delay_ms(10);
//     }
//     func_wt_exit();
// }
