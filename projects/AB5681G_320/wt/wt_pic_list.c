#include "wt_pic_list.h"

#define WT_PIC_LIST     1
#if WT_PIC_LIST
#define PIC_LIST_LOG(x,...)      printf("[WT_PIC_LIST]"x"\n",##__VA_ARGS__)
#else
#define PIC_LIST_LOG(...)
#endif



u8 wt_ui_err[UI_MAX] AT(.disp.wt);
const u8 ui_info_head[2]={0X50,0X41};
u16 ui_total        = 0;
u16 ui_ani          = 0;
u16 ui_pic          = 0;
u16 music_total     = 0;
u32 get_ui_addr(u16 index)
{
    if(index>=UI_MAX) return 0;
    u32 temp = 0;
    os_spiflash_read(&temp,UI_ADDR_INFO+4*index,4);
    return temp;
}

u32 get_ui_size(u16 index)
{
    if(index>=UI_MAX) return 0;
    u32 temp = 0;
    os_spiflash_read(&temp,UI_SIZE_INFO+4*index,4);
    return temp;
}

void get_ui_bin_info(void)
{
    os_spiflash_read(&ui_total,UI_TOTAL,2);
    os_spiflash_read(&ui_ani,UI_ANI,2);
    os_spiflash_read(&ui_pic,UI_PIC,2);
    os_spiflash_read(&music_total,MUSIC_TOTAL,2);
    if(music_total == 0xFF) music_total = 0;
    PIC_LIST_LOG("TOTAL %d ANI %d PIC %d MUSIC %d",ui_total,ui_ani,ui_pic,music_total);
}
