#ifndef _WT_BSP_COMPO_H_
#define _WT_BSP_COMPO_H_
#include "include.h"


typedef enum{
    WT_ANIMATION = 0,
    WT_TEXTBOX,
    WT_COMPO_MAX,
}WT_COMPO_INDEX;

typedef u8 (*compo_func)(u8 id,void* param);

typedef struct bsp_compo_t
{
    u8 compo_type;//组件类型
    compo_form_t* frm;//组件所属窗体
    compo_func *compo_functions;//组件功能函数数组
    u8 func_num;//组件功能函数个数
}bsp_compo_t;


u8 bsp_compo_init(void);
u8 bsp_compo_creat(WT_COMPO_INDEX compo_index,u8 id,void* param);
u8 bsp_compo_control(WT_COMPO_INDEX compo_index,u8 id,u8 func_index,void* param);


#endif // _WT_BSP_COMPO_H_
