#include "bsp_patch_wt2606.h"


#define PATCH_LOG_EN 1
#if PATCH_LOG_EN
#define PATCH_LOG(x,...)      printf("[BSP_PATCH]"x"",##__VA_ARGS__)
#else
#define PATCH_LOG(...)
#endif // PATCH_LOG_EN

//------------------------uart------------------------
//------------------------uart------------------------
//------------------------uart------------------------

uart_cfg_t wt_uart_cfg[3]={0};
/**
 * @[函数名]wt_2606B_uart_dev_open
 * @[功能] 初始化串口
 * @param dev:设备号  arg:串口属性
 * @return 0:成功 1：引脚错误
 */
u8 wt_2606B_uart_dev_open(UART_DEV dev,bsp_uart_data_t* arg)
{
    if(arg->rx_pin>=49||arg->tx_pin>=49)
    {
        PATCH_LOG(">>err pin\n");
        return 1;
    }
    if(arg->mode)
    {
        wt_uart_cfg[dev].tx=arg->tx_pin;
        wt_uart_cfg[dev].rx=arg->rx_pin;
    }
    else
    {
        wt_uart_cfg[dev].tx=arg->tx_pin;
        wt_uart_cfg[dev].rx=0;
    }
    arg->en = 1;
    bsp_uart_init(&wt_uart_cfg[dev],arg->baud,arg->cb);
    return 0;
}
/**
 * @[函数名]wt_2606B_hsuart_send_data
 * @[功能]高速串口发送数据
 * @param  buf：数据 len:数据长度
 * @return 0:成功
 */
u8 wt_2606B_hsuart_send_data(u8* buff,u16 len)
{
    hsuart_send(buff,len);
    return 0;
}
/**
 * @[函数名]wt_2606B_uart_send_data
 * @[功能]普通串口发送数据
 * @param  dev:串口设备号 buf：数据
 * @return 0:成功
 */
u8 wt_2606B_uart_send_data(UART_DEV dev,u8* buf,u16 len)
{

    bsp_uart_send_str((const uart_cfg_t*)&wt_uart_cfg[dev],buf,len);
    return 0;
}
/**
 * @[函数名]wt_2606B_uart_set_baud
 * @[功能]设置串口波特率
 * @param  dev:串口设备号 buf：数据
 * @return 0:成功
 */
u8 wt_2606B_uart_set_baud(UART_DEV dev,u32 baud)
{

    bsp_uart_baudrate_set((const uart_cfg_t*)&wt_uart_cfg[dev],baud);
    return 0;
}


