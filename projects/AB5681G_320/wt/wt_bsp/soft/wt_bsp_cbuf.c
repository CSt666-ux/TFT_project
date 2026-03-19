#include "wt_bsp_cbuf.h"


#define BSP_CBUF_LOG_EN     1
#if BSP_CBUF_LOG_EN
#define BSP_CBUF_LOG(x,...)      printf("[WT_BSP_CBUF]"x"\n",##__VA_ARGS__)
#else
#define BSP_CBUF_LOG(...)
#endif



static u8 patch_cbuf_init(bsp_cbuf_t* pbuf,u8* head,u32 len);
static u8 patch_cbuf_clear(bsp_cbuf_t* pbuf);
static u8 patch_cbuf_write(bsp_cbuf_t* pbuf,u8* data,u32 len);
static u8 patch_cbuf_read(bsp_cbuf_t* pbuf,u8* data,u32 len);




//补丁初始化BUF
static u8 patch_cbuf_init(bsp_cbuf_t* pbuf,u8* head,u32 len)
{
    if(pbuf==NULL||head==NULL||len==0)
    {
        memset(pbuf,0,sizeof(bsp_cbuf_t));
        return 1;
    }
    pbuf->buf_head = head;
    pbuf->buf_tail = head + len;
    pbuf->buf_len = len;
    patch_cbuf_clear(pbuf);
    return 0;
}
//补丁清除BUF
static u8 patch_cbuf_clear(bsp_cbuf_t* pbuf)
{
    if(pbuf->buf_head==NULL||pbuf==NULL) return 1;
    pbuf->buf_write = pbuf->buf_head;
    pbuf->buf_read  = pbuf->buf_head;
    pbuf->buf_wdata = 0;
    pbuf->buf_free  = pbuf->buf_len;
    return 0;
}
AT(.com_text.wt_cbuf)
static u8 patch_cbuf_write(bsp_cbuf_t* pbuf,u8* data,u32 len)
{
    if(pbuf==NULL||data==NULL||len==0||pbuf->buf_head==NULL) return 1;
    if(len>pbuf->buf_len) return 2;//超出BUF总长度
    u32 first_len=0,second_len=0;

    if((pbuf->buf_write+len)>pbuf->buf_tail)//传入长度是否超过尾指针
    {
        first_len  = pbuf->buf_tail - pbuf->buf_write;
        second_len = len - first_len;
        memcpy(pbuf->buf_write,data,first_len);
        memcpy(pbuf->buf_head,data+first_len,second_len);
        pbuf->buf_write = pbuf->buf_head + second_len;
    }
    else
    {
        memcpy(pbuf->buf_write,data,len);
        pbuf->buf_write += len;
    }

    if(len>pbuf->buf_free)
    {
        pbuf->buf_free  = 0;
        pbuf->buf_wdata = pbuf->buf_len;
        pbuf->buf_read  = pbuf->buf_write;
    }
    else
    {
        pbuf->buf_free  -= len;
        pbuf->buf_wdata += len;
    }
    return 0;
}
AT(.com_text.wt_cbuf)
static u8 patch_cbuf_read(bsp_cbuf_t* pbuf,u8* data,u32 len)
{
    if(pbuf->buf_head==NULL||pbuf==NULL||data==NULL||len==0) return 1;
    if(len>pbuf->buf_len) return 2;//超出BUF总长度
    if(len>pbuf->buf_wdata) return 3;//读取的数据超过存在的数据
    u32 first_len=0,second_len=0;
    if((pbuf->buf_read+len)>pbuf->buf_tail)//传入长度是否超过尾指针
    {
        first_len  = pbuf->buf_tail - pbuf->buf_read;
        second_len = len - first_len;
        memcpy(data,pbuf->buf_read,first_len);
        memcpy(data+first_len,pbuf->buf_head,second_len);
        pbuf->buf_read = pbuf->buf_head + second_len;
    }
    else
    {
        memcpy(data,pbuf->buf_read,len);
        pbuf->buf_read += len;
    }
    pbuf->buf_free += len;
    pbuf->buf_wdata -= len;
    return  0;
}

u8 bsp_cbuf_init(bsp_cbuf_t* cbuf,u8* head,u32 len)
{
    return patch_cbuf_init(cbuf,head,len);

}
AT(.com_text.wt_cbuf)
u8 bsp_cbuf_write(bsp_cbuf_t* cbuf,u8* buf,u32 len)
{
    return patch_cbuf_write(cbuf,buf,len);
}
AT(.com_text.wt_cbuf)
u8 bsp_cbuf_read(bsp_cbuf_t* cbuf,u8* buf,u32 len)
{
    return patch_cbuf_read(cbuf,buf,len);

}
u32 bsp_cbuf_get_len(bsp_cbuf_t* cbuf)
{
    if(cbuf==NULL) return 0;
    return cbuf->buf_len;
}
u32 bsp_cbuf_get_free(bsp_cbuf_t* cbuf)
{
    if(cbuf==NULL) return 0;
    return cbuf->buf_free;
}

u32 bsp_cbuf_get_wdata(bsp_cbuf_t* cbuf)
{
    if(cbuf==NULL) return 1;
    return cbuf->buf_wdata;
}

u8 bsp_cbuf_clear(bsp_cbuf_t* cbuf)
{
    return patch_cbuf_clear(cbuf);
}
void bsp_cbuf_info(bsp_cbuf_t* cbuf)
{
    BSP_CBUF_LOG("HEAD:%d",cbuf->buf_head);
    BSP_CBUF_LOG("TAIL:%d",cbuf->buf_tail);
    BSP_CBUF_LOG("TOTAL:%d",cbuf->buf_len);
    BSP_CBUF_LOG("FREE:%d",cbuf->buf_free);
    BSP_CBUF_LOG("WDATA:%d",cbuf->buf_wdata);
    BSP_CBUF_LOG("WRITE_PRT:%d",cbuf->buf_write);
    BSP_CBUF_LOG("READ_PRT:%d",cbuf->buf_read);
}



