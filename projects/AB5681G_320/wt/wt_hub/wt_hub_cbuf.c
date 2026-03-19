#include "wt_hub_cbuf.h"
#include "../wt_bsp/soft/wt_bsp_cbuf.h"

#define HUB_CBUF_LOG_EN     1
#if HUB_CBUF_LOG_EN
#define HUB_CBUF_LOG(x,...)      printf("[WT_HUB_CBUF]"x"\n",##__VA_ARGS__)
#else
#define HUB_CBUF_LOG(...)
#endif

bsp_cbuf_t cbuf[HUB_CBUF_MAX];


u8 hub_cbuf_init(hub_cbuf_t* h_cbuf,u8 index,u8* buf,u32 len,u8* buf_str)
{
    if(index>HUB_CBUF_MAX)
        return 1;
    if(bsp_cbuf_init(&cbuf[index],buf,len))
        return 2;
    h_cbuf->init = 1;
    h_cbuf->index = index;
    h_cbuf->free = cbuf[index].buf_free;
    h_cbuf->wdata = cbuf[index].buf_wdata;
    h_cbuf->len = cbuf[index].buf_len;
    h_cbuf->str = buf_str;
    return 0;
}

AT(.com_text.wt_cbuf)
u8 hub_cbuf_write(hub_cbuf_t* h_cbuf,u8* buf,u32 len)
{
    if(h_cbuf->init==0)
        return 1;
    if(len>h_cbuf->len)
        return 2;
    bsp_cbuf_write(&cbuf[h_cbuf->index],buf,len);
    h_cbuf->free = cbuf[h_cbuf->index].buf_free;
    h_cbuf->wdata = cbuf[h_cbuf->index].buf_wdata;
    h_cbuf->len = cbuf[h_cbuf->index].buf_len;
    return 0;
}

AT(.com_text.wt_cbuf)
u8 hub_cbuf_read(hub_cbuf_t* h_cbuf,u8* buf,u32 len)
{
    if(h_cbuf->init==0)
        return 1;
    if(len>h_cbuf->wdata)
        return 2;
    bsp_cbuf_read(&cbuf[h_cbuf->index],buf,len);
    h_cbuf->free = cbuf[h_cbuf->index].buf_free;
    h_cbuf->wdata = cbuf[h_cbuf->index].buf_wdata;
    h_cbuf->len = cbuf[h_cbuf->index].buf_len;
    return 0;
}
void hub_cbuf_info(hub_cbuf_t* h_cbuf)
{
    HUB_CBUF_LOG("BUF INDEX:%d",h_cbuf->index);
    HUB_CBUF_LOG("BUF LEN:%d",h_cbuf->len);
    HUB_CBUF_LOG("BUF WDATA:%d",h_cbuf->wdata);
    HUB_CBUF_LOG("BUF FREE:%d",h_cbuf->free);
    HUB_CBUF_LOG("BUF STR:%s",h_cbuf->str);
}
