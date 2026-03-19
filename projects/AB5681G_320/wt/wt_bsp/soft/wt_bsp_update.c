#include"wt_bsp_update.h"


#define BSP_UPDATE_LOG_EN     0
#if BSP_UPDATE_LOG_EN
#define BSP_UPDATE_LOG(x,...)      printf("[WT_BSP_UPDATE]"x"\n",##__VA_ARGS__)
#else
#define BSP_UPDATE_LOG(...)
#endif
u32 addr = 0;
u32 ui_addr = FLASH_UI_BASE;
void bsp_pack_info_read(void)
{
    if(ota_pack_breakpoint_info_read() == true)
    {
        BSP_UPDATE_LOG("ota_pack_breakpoint_info_read true");
        addr = ota_pack_get_curaddr();
        BSP_UPDATE_LOG("ADDR:%x",addr);
    }
}
void bsp_update_init_wt(void)
{
    BSP_UPDATE_LOG("bsp_update_init_wt");
    ota_pack_init();
    load_code_fota();
}
void bsp_ui_write(u8* buff)
{
    if((ui_addr & 0xFFF)==0)
        os_spiflash_erase(ui_addr);
    os_spiflash_program(buff,ui_addr,512);
    ui_addr += 512;
}
void bsp_ui_index_write(u8* buff,u32 addr)
{
    if((addr & 0xFFF)==0)
        os_spiflash_erase(addr);
    os_spiflash_program(buff,addr,512);
}
void bsp_code_write(u8* buff,u32 len)
{
    BSP_UPDATE_LOG("bsp_code_write");
    u32 len_temp = 0;
    u32 addr=ota_pack_get_curaddr();
//    BSP_UPDATE_LOG("ADDR:%x",addr);
    while(len)
    {
//        BSP_UPDATE_LOG("WRITE_STATUS %d",ota_pack_write(buff+len_temp));
        ota_pack_write(buff+len_temp);
        len -= 512;
        len_temp += 512;
    }
}
void bsp_update_pack_rec_finish(void)
{
    if(ota_pack_is_write_done())
    {
        BSP_UPDATE_LOG("DONE!!!");
        ota_pack_verify();
        ota_pack_done();
        unlock_code_fota();
        WDT_RST();
    }
    else
    {
        BSP_UPDATE_LOG("Fail!!!");
    }
}

