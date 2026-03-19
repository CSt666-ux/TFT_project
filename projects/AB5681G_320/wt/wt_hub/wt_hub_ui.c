#include "wt_hub_ui.h"
#include "wt_pic_list.h"
#define HUB_UI_LOG_EN     1
#if HUB_UI_LOG_EN
#define HUB_UI_LOG(x,...)      printf("[WT_HUB_UI]"x"\n",##__VA_ARGS__)
#else
#define HUB_UI_LOG(...)
#endif

#if GUI_SELECT == GUI_TFT_JD9855
    #define PNG_SINGLE_LEN_Y  360
#elif GUI_SELECT == GUI_TFT_JD9853
    #define PNG_SINGLE_LEN_Y  296
#elif GUI_SELECT == GUI_TFT_320_ST77916
    #define PNG_SINGLE_LEN_Y  360
#else
    #error "PNG_SINGLE_LEN_Y NOT DEFINE"
#endif // GUI_SELECT

#define OVERLAY_MAX       49
#define ANI_SPEED_MAX     15
u16 overlay_info[OVERLAY_MAX][3];
typedef enum{
    IDLE_MODE=0,
    PIC_ANI_MODE,
    OVERLAY_MODE,
    QRCODE_MODE,
    ANI_ONCE_MODE,
    LAST_CUT_MODE,
    MODE_MAX,
}DISPALY_MODE;

wt_hub_ui_t hub_ui_t;

compo_form_t*           wt_hub_frm          = NULL;
compo_animation_t*      wt_hub_ani          = NULL;
compo_animation_t*      wt_hub_ani_pre      = NULL;
compo_picturebox_t*     wt_hub_pic          = NULL;
compo_picturebox_t*     wt_hub_pic_pre      = NULL;
compo_picturebox_t*     wt_hub_over         = NULL;
compo_shape_t*          wt_hub_back         = NULL;
compo_qrcodebox_t*      wt_hub_qr           = NULL;

static u32 read_ui_info(u16 index)//error return 0  true return ui address
{
    if(index >= ui_total) return 0;
    u8  ui_head[2];
    u8  flag    = 0;
    u32 ui_addr = 0;
    os_spiflash_read(&ui_addr,UI_ADDR_INFO+4*index,4);
    os_spiflash_read(ui_head,ui_addr,2);
    flag = memcmp(ui_head,ui_info_head,2);
    HUB_UI_LOG("flag %d",flag);
    HUB_UI_LOG("head %x %x",ui_head[0],ui_head[1]);
    HUB_UI_LOG("err %d",wt_ui_err[index]);
    if((flag==0)&&wt_ui_err[index])
    {
        return ui_addr;
    }
    else
    {
        return 0;
    }
}
static u16 get_ani_fps(u32 ui_addr)
{
    u16 fps;
    u16 ani_y_len;
    os_spiflash_read(&ani_y_len,ui_addr+6,2);
    fps = ani_y_len/PNG_SINGLE_LEN_Y;
    if(fps == 0) return 1;
    else return fps;
}
static void _compo_creat(u16 index,void** compo,u16 x,u16 y,u32 ui_addr)
{
    HUB_UI_LOG("_compo_creat");
    u16 index_t = index - 1;
    if(index_t >= ui_ani)
    {
        compo_picturebox_t* temp_pic = compo_picturebox_create(wt_hub_frm,ui_addr);
        *compo = (void*)temp_pic;
        compo_picturebox_set_pos(temp_pic,x,y);
        compo_picturebox_set_visible(temp_pic,1);
    }
    else
    {
        compo_animation_t* temp_ani = compo_animation_create(wt_hub_frm,ui_addr);
        *compo = (void*)temp_ani;
        compo_animation_set_pos(temp_ani,x,y);
        compo_animation_set_radix(temp_ani,get_ani_fps(ui_addr));
        compo_animation_set_visible(temp_ani,1);
        compo_animation_set_index(temp_ani,0);
        compo_animation_set_interval(temp_ani,hub_ui_t.ani_speed);
    }
}
static void push_creat(u16 index)
{
    HUB_UI_LOG("push_creat");
    u16 index1             = hub_ui_t.cur_dis_index;
    u16 index2             = index;
    u32 ui_addr1           = read_ui_info(index1-1);
    u32 ui_addr2           = read_ui_info(index2-1);
    screen_push_mode* temp = &hub_ui_t.push_mode;
    temp->x1               = GUI_SCREEN_CENTER_X;
    temp->y1               = GUI_SCREEN_CENTER_Y;
    switch(temp->mode)
    {
        case P_UP:
            temp->x2 =  GUI_SCREEN_CENTER_X;
            temp->y2 =  (u16)(GUI_SCREEN_CENTER_Y+GUI_SCREEN_HEIGHT);
            break;
        case P_DOWN:
            temp->x2 =  GUI_SCREEN_CENTER_X;
            temp->y2 =  (u16)(GUI_SCREEN_CENTER_Y-GUI_SCREEN_HEIGHT);
            break;
        case P_LEFT:
            temp->x2 =  (u16)(GUI_SCREEN_CENTER_X+GUI_SCREEN_WIDTH);
            temp->y2 =  GUI_SCREEN_CENTER_Y;
            break;
        case P_RIGHT:
            temp->x2 =  (u16)(GUI_SCREEN_CENTER_X-GUI_SCREEN_WIDTH);
            temp->y2 =  GUI_SCREEN_CENTER_Y;
            break;
    }
    HUB_UI_LOG("x1 %d y1 %d x2 %d y2 %d",(short int)temp->x1,(short int)temp->y1,(short int)temp->x2,(short int)temp->y2);
    if(index1>ui_ani)
    {
        HUB_UI_LOG("1");
        _compo_creat(index1,(void**)(&wt_hub_pic_pre),temp->x1,temp->y1,ui_addr1);
    }
    else
    {
        HUB_UI_LOG("2");
        _compo_creat(index1,(void**)(&wt_hub_ani_pre),temp->x1,temp->y1,ui_addr1);
    }

    if(index2>ui_ani)
    {
        HUB_UI_LOG("3");
        _compo_creat(index2,(void**)(&wt_hub_pic),temp->x2,temp->y2,ui_addr2);
    }
    else
    {
        HUB_UI_LOG("4");
        _compo_creat(index2,(void**)(&wt_hub_ani),temp->x2,temp->y2,ui_addr2);
    }
    hub_ui_t.cur_dis_index = index;
}
AT(.com_text.wet_ui)
static void push_compo_set_pos(u16 x1,u16 y1,u16 x2,u16 y2)
{
    if(wt_hub_pic_pre!=NULL)
    {
        compo_picturebox_set_pos(wt_hub_pic_pre,x1,y1);
    }
    if(wt_hub_ani_pre!=NULL)
    {
        compo_animation_set_pos(wt_hub_ani_pre,x1,y1);
    }

    if(wt_hub_pic!=NULL)
    {
        compo_picturebox_set_pos(wt_hub_pic,x2,y2);
    }
    if(wt_hub_ani!=NULL)
    {
        compo_animation_set_pos(wt_hub_ani,x2,y2);
    }
}
AT(.com_text.wet_ui)
static void _push_func(void)
{
    screen_push_mode* temp = &hub_ui_t.push_mode;
    u8 interval            = temp->interval;
    if(temp->mode != P_NORMAL && temp->cnt >= temp->interval)
    {
        temp->cnt = 0;
        switch(hub_ui_t.push_mode.mode)
        {
            case P_UP:
                temp->y1  =  (short int)(temp->y1-interval) <= (short int)(GUI_SCREEN_CENTER_Y-GUI_SCREEN_HEIGHT) ? (GUI_SCREEN_CENTER_Y-GUI_SCREEN_HEIGHT) : (temp->y1-interval);
                temp->y2  =  (short int)(temp->y2-interval) <= (short int)(GUI_SCREEN_CENTER_Y) ? GUI_SCREEN_CENTER_Y : (temp->y2-interval);
                break;
            case P_DOWN:
                temp->y1  =  (short int)(temp->y1+interval) >= (short int)(GUI_SCREEN_CENTER_Y+GUI_SCREEN_HEIGHT) ?  (u16)(GUI_SCREEN_CENTER_Y+GUI_SCREEN_HEIGHT) : (temp->y1+interval);
                temp->y2  =  (short int)(temp->y2+interval) >= (short int)(GUI_SCREEN_CENTER_Y) ? GUI_SCREEN_CENTER_Y : (temp->y2+interval);
                break;
            case P_LEFT:
                temp->x1  =  (short int)(temp->x1-interval) <= (short int)(GUI_SCREEN_CENTER_X-GUI_SCREEN_WIDTH) ?  (GUI_SCREEN_CENTER_X-GUI_SCREEN_WIDTH) : (temp->x1-interval);
                temp->x2  =  (short int)(temp->x2-interval) <= (short int)(GUI_SCREEN_CENTER_X) ? GUI_SCREEN_CENTER_X : (temp->x2-interval);
                break;
            case P_RIGHT:
                temp->x1  =  (short int)(temp->x1+interval) >= (short int)(GUI_SCREEN_CENTER_X+GUI_SCREEN_WIDTH) ?  (u16)(GUI_SCREEN_CENTER_X+GUI_SCREEN_WIDTH) : (temp->x1+interval);
                temp->x2  =  (short int)(temp->x2+interval) >= (short int)GUI_SCREEN_CENTER_X ? GUI_SCREEN_CENTER_X : (temp->x2+interval);
                break;
        }
        push_compo_set_pos(temp->x1,temp->y1,temp->x2,temp->y2);
    }
}


static u8 ui_destroy(void)
{
    if(wt_hub_frm == NULL) return 1;
    compo_form_destroy(wt_hub_frm);
    wt_hub_frm              = NULL;
    wt_hub_ani              = NULL;
    wt_hub_ani_pre          = NULL;
    wt_hub_pic              = NULL;
    wt_hub_pic_pre          = NULL;
    wt_hub_over             = NULL;
    wt_hub_back             = NULL;
    wt_hub_qr               = NULL;
    if(hub_ui_t.cur_dis_mode != PIC_ANI_MODE) hub_ui_t.cur_dis_index = 0;
    hub_ui_t.overlay_num    = 0;
    hub_ui_t.cur_dis_mode   = IDLE_MODE;
    return 0;
}
static u8 screen_clear(void)
{
    hub_ui_t.cur_dis_mode = IDLE_MODE;
    ui_destroy();
    return 0;
}
static u8 ui_clear(void)
{
    if(wt_hub_frm != NULL) ui_destroy();
    wt_hub_frm = compo_form_create(true);
    return 0;
}


static void overlay_compo_creat(u32 ui_addr)
{
    for(int i = 0;i<hub_ui_t.overlay_max;i++)
    {
        wt_hub_over = compo_picturebox_create(wt_hub_frm,ui_addr);
        widget_set_align_center(wt_hub_over->img,false);
        compo_picturebox_set_visible(wt_hub_over,0);
        compo_setid(wt_hub_over,i+1);
    }
}
static u8 ani_status_control(u8 status)
{
//    HUB_UI_LOG("ani_status_control");
    if(hub_ui_t.cur_dis_mode!=PIC_ANI_MODE) return 1;
    if(wt_hub_ani == NULL)                  return 1;

    if(status == 0)         compo_animation_set_interval(wt_hub_ani,0);//暂停
    else if(status == 1)    compo_animation_set_interval(wt_hub_ani,hub_ui_t.ani_speed);//继续
    else                    return 1;
    return 0;
}

static u8 ani_speed_contorl(u8 speed)
{
//    HUB_UI_LOG("CUR %d MODE %d",hub_ui_t.cur_dis_mode,PIC_ANI_MODE);
    if(hub_ui_t.cur_dis_mode!=PIC_ANI_MODE) return 1;
    if(speed == 0 || speed > ANI_SPEED_MAX) return 1;
    if(wt_hub_ani->interval == 0) hub_ui_t.ani_speed = speed;
    else compo_animation_set_interval(wt_hub_ani,speed);
    hub_ui_t.ani_speed = speed;
    return 0;
}

static u8 display_normal(u16 index,u8 speed,u8 mode,u8 interval)
{
    if(index > ui_total||index == 0)                    return 1;
    if(speed > ANI_SPEED_MAX)                           return 2;
    u16 index_t = index - 1;
    u32 ui_addr = read_ui_info(index_t);
    if(ui_addr==0)                                      return 3;
    if(mode>=P_MAX)                                     return 4;
    if(interval >10)                                    return 5;
    ui_clear();
    hub_ui_t.cur_dis_mode = PIC_ANI_MODE;
//    HUB_UI_LOG("MODE %d",hub_ui_t.cur_dis_mode);
    if(hub_ui_t.cur_dis_index == 0) hub_ui_t.push_mode.mode = P_NORMAL;
    else                            hub_ui_t.push_mode.mode = mode;


    if(speed!=0) hub_ui_t.ani_speed = speed;
    if(mode == P_NORMAL || hub_ui_t.cur_dis_index == 0)
    {
//        HUB_UI_LOG("NO CUR DIS INDEX");

        hub_ui_t.cur_dis_index = index;
        if(index_t >= ui_ani)
        {
            wt_hub_pic = compo_picturebox_create(wt_hub_frm,ui_addr);
            compo_picturebox_set_pos(wt_hub_pic,GUI_SCREEN_CENTER_X,GUI_SCREEN_CENTER_Y);
            compo_picturebox_set_visible(wt_hub_pic,1);
        }
        else
        {
            wt_hub_ani = compo_animation_create(wt_hub_frm,ui_addr);
            compo_animation_set_pos(wt_hub_ani,GUI_SCREEN_CENTER_X,GUI_SCREEN_CENTER_Y);
            compo_animation_set_radix(wt_hub_ani,get_ani_fps(ui_addr));
            compo_animation_set_visible(wt_hub_ani,1);
            compo_animation_set_index(wt_hub_ani,0);
            compo_animation_set_interval(wt_hub_ani,speed);
        }
    }
    else
    {
//        HUB_UI_LOG("CUR DIS INDEX");
        if(interval!= 0) hub_ui_t.push_mode.interval = interval;
        hub_ui_t.push_mode.cnt = 0;
        push_creat(index);
    }

    return 0;
}
static u8 ani_once_last_set_ui(u16 index,u8 speed,u8 mode)
{
    if(index>ui_ani||index == 0)                        return 1;
    if(mode == 0 || mode>2)                             return 2;
    if(speed >ANI_SPEED_MAX)                            return 3;
    u16 index_t = index - 1;
    u32 ui_addr = read_ui_info(index_t);
    if(ui_addr==0)                                      return 4;
    ui_clear();
    hub_ui_t.singl_speed = speed == 0 ? hub_ui_t.singl_speed : speed;
    hub_ui_t.cur_dis_mode = (mode == 1 ? ANI_ONCE_MODE : LAST_CUT_MODE);
//    HUB_UI_LOG("cur dis mode %d",hub_ui_t.cur_dis_mode);
    wt_hub_ani = compo_animation_create(wt_hub_frm,ui_addr);
    compo_animation_set_pos(wt_hub_ani,GUI_SCREEN_CENTER_X,GUI_SCREEN_CENTER_Y);
    compo_animation_set_radix(wt_hub_ani,get_ani_fps(ui_addr));
    compo_animation_set_visible(wt_hub_ani,1);
    compo_animation_set_index(wt_hub_ani,0);
    compo_animation_set_interval(wt_hub_ani,0);
    return 0;
}
static void ani_once_last_display(void)
{

    if(hub_ui_t.cur_dis_mode != ANI_ONCE_MODE && hub_ui_t.cur_dis_mode != LAST_CUT_MODE) return;
    switch(hub_ui_t.cur_dis_mode)
    {
        case ANI_ONCE_MODE:
            if(tick_check_expire(wt_hub_ani->ticks,hub_ui_t.singl_speed*10))
            {
                wt_hub_ani->ticks = tick_get();
                wt_hub_ani->index++;
                if(wt_hub_ani->index >= wt_hub_ani -> radix)
                {
                    hub_ui_t.cur_dis_mode = IDLE_MODE;
                    compo_animation_set_visible(wt_hub_ani,0);
                }
                else
                {
                    widget_image_cut(wt_hub_ani->img,0,wt_hub_ani->hei*wt_hub_ani->index,wt_hub_ani->wid,wt_hub_ani->hei);
                    compo_animation_set_visible(wt_hub_ani,1);
                }
            }
            break;
        case LAST_CUT_MODE:
            if(tick_check_expire(wt_hub_ani->ticks,hub_ui_t.singl_speed*10))
            {
                wt_hub_ani->ticks = tick_get();
                wt_hub_ani->index++;
                if(wt_hub_ani->index >= wt_hub_ani -> radix)
                {
                    hub_ui_t.cur_dis_mode = IDLE_MODE;
                    wt_hub_ani->index = wt_hub_ani->radix-1;
                }
                else
                {
                    widget_image_cut(wt_hub_ani->img,0,wt_hub_ani->hei*wt_hub_ani->index,wt_hub_ani->wid,wt_hub_ani->hei);
                    compo_animation_set_visible(wt_hub_ani,1);
                }
            }
            break;
        default:
            break;
    }
}


static u8 overlay(u8* data,u16 len)
{
    if((len%6)!= 0) return 1;
    ui_clear();
    hub_ui_t.cur_dis_mode = OVERLAY_MODE;
    u32 ui_addr = 0;
    while(len)
    {
        overlay_info[hub_ui_t.overlay_num][0] = ((data[0]<<8)|data[1])-1;
        overlay_info[hub_ui_t.overlay_num][1] = (data[2]<<8)|data[3];
        overlay_info[hub_ui_t.overlay_num][2] = (data[4]<<8)|data[5];
        len-=6;
        data+=6;
        hub_ui_t.overlay_num++;
        if(hub_ui_t.overlay_num>=hub_ui_t.overlay_max) break;
    }
    if(overlay_info[0][0]>=ui_ani)
    {
        ui_addr =  read_ui_info(overlay_info[0][0]);
        if(ui_addr)
        {
            wt_hub_pic = compo_picturebox_create(wt_hub_frm,ui_addr);
            compo_picturebox_set_pos(wt_hub_pic,overlay_info[0][1]+GUI_SCREEN_CENTER_X,overlay_info[0][2]+GUI_SCREEN_CENTER_Y);
            compo_picturebox_set_visible(wt_hub_pic,1);
        }
    }
    else
    {
        ui_addr =  read_ui_info(overlay_info[0][0]);
        if(ui_addr)
        {
            wt_hub_ani = compo_animation_create(wt_hub_frm,ui_addr);
            compo_animation_set_radix(wt_hub_ani,get_ani_fps(ui_addr));
            compo_animation_set_interval(wt_hub_ani,8);
            compo_animation_set_index(wt_hub_ani,0);
            compo_animation_set_pos(wt_hub_ani,overlay_info[0][1]+GUI_SCREEN_CENTER_X,overlay_info[0][2]+GUI_SCREEN_CENTER_Y);
            compo_animation_set_visible(wt_hub_ani,1);
        }
    }
    overlay_compo_creat(ui_addr);
    for(u16 i = 1;i<hub_ui_t.overlay_num;i++)
    {
        wt_hub_over = compo_getobj_byid(i);
        ui_addr     = read_ui_info(overlay_info[i][0]);
        if(ui_addr)
        {
            compo_picturebox_set(wt_hub_over,ui_addr);
            compo_picturebox_set_pos(wt_hub_over,overlay_info[i][1],overlay_info[i][2]);
            compo_picturebox_set_visible(wt_hub_over,1);
        }
        else continue;
    }
    return 0;
}
static u8 qr_code_display(u8* data,u16 len,u16 qr_wide)
{
    if(len+1>200) return 1;
    u8 data_temp[200];
    memset(data_temp,0,200);
    memcpy(data_temp,data,len);
    ui_clear();
    hub_ui_t.cur_dis_mode = QRCODE_MODE;
    wt_hub_qr = compo_qrcodebox_create(wt_hub_frm,QRCODE_TYPE_2D,len+1);
    compo_qrcodebox_set(wt_hub_qr,data_temp);
    compo_qrcodebox_set_bitwid_by_qrwid(wt_hub_qr,qr_wide);
    return 0;
}


u8 wt_hub_ui_init(void)
{
    memset(&hub_ui_t,0,sizeof(wt_hub_ui_t));
    hub_ui_t.ani_speed                  = 8;
    hub_ui_t.singl_speed                = 8;
    hub_ui_t.overlay_max                = OVERLAY_MAX;
    hub_ui_t.overlay_num                = 0;
    hub_ui_t.cur_dis_mode               = IDLE_MODE;
    hub_ui_t.cur_dis_index              = 0;
    hub_ui_t.push_mode.mode             = P_NORMAL;
    hub_ui_t.push_mode.x1               = 0;
    hub_ui_t.push_mode.y1               = 0;
    hub_ui_t.push_mode.x2               = 0;
    hub_ui_t.push_mode.y2               = 0;
    hub_ui_t.push_mode.interval         = 1;
    hub_ui_t.push_mode.cnt              = 0;
    hub_ui_t.push_mode.push_func        =_push_func;
    hub_ui_t.wt_ani_speed               = ani_speed_contorl;
    hub_ui_t.wt_ani_status              = ani_status_control;
    hub_ui_t.wt_ui_destroy              = screen_clear;
    hub_ui_t.wt_display                 = display_normal;
    hub_ui_t.wt_overlay                 = overlay;
    hub_ui_t.wt_qr_display              = qr_code_display;
    hub_ui_t.wt_singl_set_ui            = ani_once_last_set_ui;
    hub_ui_t.wt_singl_display           = ani_once_last_display;
}
