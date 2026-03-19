#ifndef _WT_PIC_LIST_H_
#define _WT_PIC_LIST_H_
#include "include.h"

#define CODE_ADDR_INFO  (FLASH_PKG_START)           //程序压缩包起始地址
#define UI_NUM_INFO     (FLASH_UI_BASE)             //资源起始地址
#define UI_TOTAL        (UI_NUM_INFO)               //图像总数
#define UI_ANI          (UI_NUM_INFO+2)             //动图总数
#define UI_PIC          (UI_NUM_INFO+4)             //图片总数
#define MUSIC_TOTAL     (UI_NUM_INFO+6)             //音频总数

#define UI_ADDR_INFO    (UI_NUM_INFO+0x1000)        //图像地址起始位置
#define UI_SIZE_INFO    (UI_NUM_INFO+0x2000)        //图像大小起始位置

#define UI_MAX          (1024)                      //图像支持最大个数 

#define UI_SIZE_MAX     (FLASH_UI_SIZE)             //资源占用空间大小
#define CODE_SIZE_MAX   (FLASH_PKG_SIZE)            //压缩程序占用空间大小
#define CODE_UI_TOTAL   (FLASH_UI_SIZE+FLASH_PKG_SIZE)


#define BUSY_STATUS     1                           //BUSY脚状态 1-高电平有效 0-低电平有效

extern u16 ui_total;
extern u16 ui_ani;
extern u16 ui_pic;
extern u16 music_total;
extern u8 wt_ui_err[UI_MAX] AT(.disp.wt);
extern const u8 ui_info_head[2];


void get_ui_bin_info(void);
u32 get_ui_addr(u16 index);
u32 get_ui_size(u16 index);

#endif//_WT_PIC_LIST_H_
