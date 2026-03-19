//#include "wt_animation_compo.h"

////#include "../../wt_pic_list.h"

//
//
//#define WT_ANIMA_LOG_EN     1
//#if WT_ANIMA_LOG_EN
//#define WT_ANIMA_LOG(x,...)      printf("[WT_ANIMA]"x"\n",##__VA_ARGS__)
//#else
//#define WT_ANIMA_LOG(...)
//#endif
//
//compo_animation_t*animation=NULL;
//
//animation_func ani_func_list[ANI_MAX]={0};
//
//static u8 wt_animation_set(u8 id,void* param);
//static u8 wt_animation_radix(u8 id,void* param);
//static u8 wt_animation_speed(u8 id,void* param);
//static u8 wt_animation_visble(u8 id,void* param);
//
//
////创建组件
// u8 wt_animation_creat(void* frm,u8 id,void* param)
//{
//    WT_ANIMA_LOG("%s",__func__);
//    u16* temp=(u16*)param;
//    animation = compo_animation_create(frm,pic_list[temp[0]][1]);
//    WT_ANIMA_LOG("%d",animation);
//    compo_setid(animation,id);
//    compo_animation_set_pos(animation,temp[1],temp[2]);
//    return 0;
//}
//
//void** get_animation_func(void)
//{
//    ani_func_list[ANI_SET]=wt_animation_set;
//    ani_func_list[ANI_RADIX]=wt_animation_radix;
//    ani_func_list[ANI_SPEED]=wt_animation_speed;
//    ani_func_list[ANI_VISIBLE]=wt_animation_visble;
//    return ani_func_list;
//}
//
////设置拼图个数
//static u8 wt_animation_radix(u8 id,void* param)
//{
//    WT_ANIMA_LOG("%s",__func__);
//    u16* temp = (u16*)param;
//    animation = compo_getobj_byid (id);
//    WT_ANIMA_LOG("%d",animation);
//    compo_animation_set_radix(animation,*temp);
//
//    return 0;
//}
////设置图像
//static u8 wt_animation_set(u8 id,void* param)
//{
//    WT_ANIMA_LOG("%s",__func__);
//    u8* temp = (u8*)param;//因为资源地址的原因所以为u32
//    WT_ANIMA_LOG("%d",*temp);
//    animation = compo_getobj_byid (id);
//    WT_ANIMA_LOG("%d",animation);
//    compo_animation_set(animation,pic_list[*temp][1]);
//    return 0;
//}
//
//static u8 wt_animation_speed(u8 id,void* param)
//{
//    WT_ANIMA_LOG("%s",__func__);
//    u16* temp = (u16*) param;
//    animation = compo_getobj_byid (id);
//    WT_ANIMA_LOG("%d",animation);
//    compo_animation_set_interval(animation,*temp);
//    return 0;
//}
//
//static u8 wt_animation_visble(u8 id,void* param)
//{
//    WT_ANIMA_LOG("%s",__func__);
//    u16* temp = (u16*) param;
//    WT_ANIMA_LOG("%d",*temp);
//    animation = compo_getobj_byid (id);
//    WT_ANIMA_LOG("%d",animation);
//    compo_animation_set_visible(animation,*temp);
//    return 0;
//}
