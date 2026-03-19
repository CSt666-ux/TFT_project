#include"wt_hub_music.h"
#include"wt_pic_list.h"
#define HUB_MUSIC_LOG_EN     1
#if HUB_MUSIC_LOG_EN
#define HUB_MUSIC_LOG(x,...)      printf("[WT_HUB_MUSIC]"x"\n",##__VA_ARGS__)
#else
#define HUB_MUSIC_LOG(...)
#endif

#define WT_GPIO_DIR  GPIOEDIR
#define WT_GPIO      GPIOE
#define WT_PIN       0

wt_hub_music_t hub_music_t =
{
    .index  = 0,
    .mode   = SINGLE_PLAY,
    .status = M_STOP,
    .vol    = 32,
    .m_addr = 0,
    .m_size = 0,
};

u8 hub_music_status_control(M_PLAY_STATUS status)
{
    if(status >= M_MAX)              return 1;
    if(hub_music_t.status == M_STOP) return 2;
    hub_music_t.status = status;
    music_control(status);
    return 0;
}

// void hub_bust_on(void)
// {
//     printf(">>>>>>>>>>>>>>>>>>>>>> busy_on \n");
//     #if (BUSY_STATUS == 1)
//         GPIOE |= BIT(WT_PIN);
//     #else
//         GPIOE &= ~BIT(WT_PIN);
//     #endif
// }
// void hub_busy_off(void)
// {
//     printf(">>>>>>>>>>>>>>>>>>>>>> busy_off \n");
//     #if (BUSY_STATUS == 1)
//         GPIOE &= ~BIT(WT_PIN);
//     #else
//         GPIOE |= BIT(WT_PIN);
//     #endif
// }
// void hub_music_init(void)
// {
//     bsp_set_volume(hub_music_t.vol);

//     GPIOEPD   &= ~BIT(WT_PIN);
//     GPIOEPU   |=  BIT(WT_PIN);
//     GPIOEFEN  &= ~BIT(WT_PIN);
//     GPIOEDE   |= BIT(WT_PIN);
//     GPIOEDIR  &= ~BIT(WT_PIN);
//     GPIOE     &= ~BIT(WT_PIN);
//     //WT_GPIO_DIR &= ~BIT(WT_PIN);
//     //hub_busy_off();
// }

#if 1
void hub_bust_on(void)
{
    printf(">>>>>>>>>>>>>>>>>>>>>> busy_on \n");
    #if (BUSY_STATUS == 1)
        //WT_GPIO |= BIT(WT_PIN);
        GPIOEPD   &= ~BIT(WT_PIN);
        GPIOEPU   |=  BIT(WT_PIN);
        GPIOEFEN  &= ~BIT(WT_PIN);
        GPIOEDE   |= BIT(WT_PIN);
        GPIOEDIR  &= ~BIT(WT_PIN);
        GPIOE |= BIT(WT_PIN);
    #else
        GPIOE &= ~BIT(WT_PIN);
        //WT_GPIO &= ~BIT(WT_PIN);
    #endif
}
void hub_busy_off(void)
{
    printf(">>>>>>>>>>>>>>>>>>>>>> busy_off \n");
    #if (BUSY_STATUS == 1)
        //WT_GPIO &= ~BIT(WT_PIN);
        GPIOEPD   |=  BIT(WT_PIN);
        GPIOEPU   &= ~BIT(WT_PIN);
        GPIOEFEN  &= ~BIT(WT_PIN);
        GPIOEDE   |= BIT(WT_PIN);
        GPIOEDIR  |= BIT(WT_PIN);
        //GPIOE     &= ~BIT(WT_PIN);
    #else
        GPIOE |= BIT(WT_PIN);
        //WT_GPIO |= BIT(WT_PIN);
    #endif
}
void hub_music_init(void)
{
    bsp_set_volume(hub_music_t.vol);

    GPIOEPD   &= ~BIT(WT_PIN);
    GPIOEPU   |=  BIT(WT_PIN);
    GPIOEFEN  &= ~BIT(WT_PIN);
    GPIOEDE   |= BIT(WT_PIN);
    GPIOEDIR  &= ~BIT(WT_PIN);
    GPIOE     &= ~BIT(WT_PIN);
    //WT_GPIO_DIR &= ~BIT(WT_PIN);
    //hub_busy_off();
}
#endif

u8 hub_music_index_play(u16 index)
{
    if(index >= music_total) return 1;
    HUB_MUSIC_LOG("music_total %d index %d",music_total,index);
    hub_music_t.index = index;
    u16 temp = index + ui_total;
    os_spiflash_read(&hub_music_t.m_addr,UI_ADDR_INFO+(temp*4),4);
    os_spiflash_read(&hub_music_t.m_size,UI_SIZE_INFO+(temp*4),4);
    void register_spi_read_function(void* read_func);
    register_spi_read_function(os_spiflash_read);
    mp3_res_play(hub_music_t.m_addr,hub_music_t.m_size);
    hub_music_t.status = M_PLAYIGN;
    return 0;
}
void hub_music_end_play(void)
{
    if(!mp3_res_process())
    {
        hub_music_t.status = M_STOP;
        hub_busy_off();
    }
}
u8 hub_music_set_vol(u8 vol)
{
    if(vol>32) return 1;
    bsp_set_volume(vol);
    hub_music_t.vol = vol;
    return 0;
}
u8 hub_music_set_mode(M_PLAY_MODE mode);
