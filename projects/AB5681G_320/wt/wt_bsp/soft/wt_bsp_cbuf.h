#ifndef _BSP_CBUF_H_
#define _BSP_CBUF_H_
#include "include.h"

typedef struct bsp_cbuf_t
{
    u8* buf_head;//BUF头指针
    u8* buf_tail;//BUF尾指针
    u8* buf_write;//BUF写指针
    u8* buf_read;//BUF读指针
    u32  buf_wdata;//BUF未被读取数据个数
    u32  buf_len;//BUF总长度
    u32  buf_free;//BUF剩余容量
}bsp_cbuf_t;

u8 bsp_cbuf_init(bsp_cbuf_t* cbuf,u8* head,u32 len);
u8 bsp_cbuf_write(bsp_cbuf_t* cbuf,u8* buf,u32 len);
u8 bsp_cbuf_read(bsp_cbuf_t* cbuf,u8* buf,u32 len);
u32 bsp_cbuf_get_len(bsp_cbuf_t* cbuf);
u32 bsp_cbuf_get_free(bsp_cbuf_t* cbuf);
u32 bsp_cbuf_get_wdata(bsp_cbuf_t* cbuf);
u8 bsp_cbuf_clear(bsp_cbuf_t* cbuf);
void bsp_cbuf_info(bsp_cbuf_t* cbuf);



#endif//_BSP_CBUF_H_
