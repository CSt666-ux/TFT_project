#ifndef _WT_BSP_UPDATE_H
#define _WT_BSP_UPDATE_H
#include"include.h"
#define UPDATA_PACK_SIZE  (0xAF000)
void bsp_pack_info_read(void);
void bsp_update_init_wt(void);
void bsp_code_write(u8* buff,u32 len);
void bsp_ui_write(u8* buff);
void bsp_update_pack_rec_finish(void);

void bsp_ui_index_write(u8* buff,u32 addr);
#endif//_WT_BSP_UPDATE_H
