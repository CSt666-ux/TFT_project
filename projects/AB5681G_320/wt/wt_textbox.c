#include "include.h"
#include "func.h"
#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif

 enum WT_ID_INDEX wt_id_index;
void wt_textbox_init(compo_form_t* frm)
{
	printf("%s\n",__func__);
	//BLK
    compo_shape_t *BLK = compo_shape_create(frm,COMPO_SHAPE_TYPE_RECTANGLE);
    compo_setid(BLK,WT_ID1);
    compo_shape_set_location(BLK,120,160,240,320);
    compo_shape_set_color(BLK,COLOR_WHITE);

    //文本框
    compo_textbox_t *txt = compo_textbox_create(frm,119);
    compo_setid(txt,WT_ID2);
    compo_textbox_set_font(txt,0);
    compo_textbox_set_forecolor(txt,COLOR_BLACK);
    compo_textbox_set_location(txt,120,140,240,210);
    compo_textbox_set_multiline(txt,true);
    //男女声
    txt = compo_textbox_create(frm,4);
    compo_setid(txt,WT_ID3);
    compo_textbox_set_font(txt,0);//UI_BUF_0FONT_FONT_WT_BIN);
    compo_textbox_set_forecolor(txt,COLOR_BLACK);
    compo_textbox_set_location(txt,120,261,60,30);
    //速度
    txt = compo_textbox_create(frm,5);
    compo_setid(txt,WT_ID4);
    compo_textbox_set_font(txt,0);//UI_BUF_0FONT_FONT_WT_BIN);
    compo_textbox_set_forecolor(txt,COLOR_BLACK);
    compo_textbox_set_location(txt,58,297,112,30);
    //音量
    txt = compo_textbox_create(frm,5);
    compo_setid(txt,WT_ID5);
    compo_textbox_set_font(txt,0);//UI_BUF_0FONT_FONT_WT_BIN);
    compo_textbox_set_forecolor(txt,COLOR_BLACK);
    compo_textbox_set_location(txt,178,297,112,30);
}
