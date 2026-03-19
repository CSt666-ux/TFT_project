#include "wt_bsp_compo.h"
#include "../compo/wt_animation_compo.h"

#define BSP_COMPO_LOG_EN     1
#if BSP_COMPO_LOG_EN
#define BSP_COMPO_LOG(x,...)      printf("[WT_BSP_COMPO]"x"\n",##__VA_ARGS__)
#else
#define BSP_COMPO_LOG(...)
#endif
bsp_compo_t compo_handle[WT_COMPO_MAX]={0};//每个组件一个控制句柄
compo_func wt_animation_func[ANI_MAX]={0};
compo_form_t* frm=NULL;
compo_shape_t *BLK=NULL;


u8 bsp_compo_init(void)
{

    if(frm!=NULL) return 1;//已经初始化
    frm=compo_form_create(true);
    func_cb.frm_main = frm;
    BLK = compo_shape_create(frm,COMPO_SHAPE_TYPE_RECTANGLE);
    compo_shape_set_location(BLK,GUI_SCREEN_WIDTH/2,GUI_SCREEN_HEIGHT/2,GUI_SCREEN_WIDTH,GUI_SCREEN_HEIGHT);
    compo_shape_set_color(BLK,COLOR_WHITE);
    for(u8 i=0;i<WT_COMPO_MAX;i++)
    {
        compo_handle[i].frm=frm;
        compo_handle[i].compo_type=i;
    }
    return 0;
}

u8 bsp_compo_creat(WT_COMPO_INDEX compo_index,u8 id,void* param)
{
    if(frm==NULL) return 1;//窗体无初始化
    switch(compo_index)
    {
        case WT_ANIMATION:
            wt_animation_creat(compo_handle[WT_ANIMATION].frm,id,param);
            compo_handle[WT_ANIMATION].func_num = ANI_MAX;
            compo_handle[WT_ANIMATION].compo_functions = (compo_func*)(get_animation_func());
            return 0;
            break;
        default:
            return 2;
            break;
    }
}



u8 bsp_compo_control(WT_COMPO_INDEX compo_index,u8 id,u8 func_index,void* param)
{
    if(frm==NULL) return 1;//窗体无初始化
    switch(compo_index)
    {
        case WT_ANIMATION:
            compo_handle[WT_ANIMATION].compo_functions[func_index](id,param);
            return 0;
            break;
        default:
            return 2;
            break;
    }
}


