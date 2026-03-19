#ifndef _WT_ANIMATION_COMPO_H_
#define _WT_ANIMATION_COMPO_H_

#include "include.h"

typedef enum{
    ANI_SET=0,
    ANI_POS,
    ANI_RADIX,
    ANI_SPEED,
    ANI_VISIBLE,
    ANI_LOCATION,
    ANI_MAX,
}ANIMATION_FUNC_INDEX;

typedef void* (*animation_func)(u8 id,void* param);
extern animation_func ani_func_list[ANI_MAX];

u8 wt_animation_creat(void* frm,u8 id,void* param);//创建组件
void** get_animation_func(void);//推送功能函数

#endif //_WT_ANIMATION_COMPO_H_
