#ifndef _WT_HUB_MUSIC_H_
#define _WT_HUB_MUSIC_H_
#include "include.h"

typedef enum{
    SINGLE_PLAY,
    LOOP_PLAY,
    MAX_PLAY,
}M_PLAY_MODE;
typedef enum{
    M_STOP,
    M_PASUE,
    M_PLAYIGN,
    M_MAX,
}M_PLAY_STATUS;
typedef struct
{
    u8  status;
    u8  mode;
    u8  vol;
    u16 index;
    u32 m_addr;
    u32 m_size;
}wt_hub_music_t;

void hub_music_init(void);
void hub_music_end_play(void); //主循环中调用
u8   hub_music_index_play(u16 index);
u8   hub_music_set_vol(u8 vol);
u8   hub_music_status_control(M_PLAY_STATUS status);
u8   hub_music_set_mode(M_PLAY_MODE mode);


#endif//_WT_HUB_MUSIC_H_
