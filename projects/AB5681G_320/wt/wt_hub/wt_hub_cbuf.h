#ifndef _WT_HUB_CBUF_H_
#define _WT_HUB_CBUF_H_
#include "include.h"

#define HUB_CBUF_MAX 5
typedef struct hub_cbuf_t
{
     u8  init;
     u8  index;
     u8* str;
    u32  free;
    u32  wdata;
    u32  len;
}hub_cbuf_t;

u8 hub_cbuf_init(hub_cbuf_t* h_cbuf,u8 index,u8* buf,u32 len,u8* buf_str);
u8 hub_cbuf_write(hub_cbuf_t* h_cbuf,u8* buf,u32 len);
u8 hub_cbuf_read(hub_cbuf_t* h_cbuf,u8* buf,u32 len);
void hub_cbuf_info(hub_cbuf_t* h_cbuf);
#endif//_WT_HUB_CBUF_H_
