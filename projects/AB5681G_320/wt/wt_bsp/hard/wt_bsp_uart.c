#include "wt_bsp_uart.h"
#include "wt/wt_bsp/patch/bsp_patch_wt2606.h"

#define BSP_UART_LOG_EN     0
#if BSP_UART_LOG_EN
#define BSP_UART_LOG(x,...)      printf("[WT_BSP_UART]"x"\n",##__VA_ARGS__)
#else
#define BSP_UART_LOG(...)
#endif


bsp_uart_data_t* uart_dev[UART_DEV_MAX]={0};
/**
 * @[函数名称]bsp_uart_dev_open
 * @[功能]打开串口
 * @param dev:串口设备号 arg:串口属性
 * @return 0:成功 1:引脚错误
 */
u8 bsp_uart_dev_open(UART_DEV dev,bsp_uart_data_t* arg)
{
    u8 status = 0;
    #if 1
    status = wt_2606B_uart_dev_open(dev,arg);
    if(!status)
    {
        uart_dev[dev] = arg;
        return 0;
    }
    else return 1;
    #endif
}
/**
 * @[函数名称]bsp_uart_send_data
 * @[功能]串口发送数据
 * @param dev:串口设备号 buf：数据 len:数据长度
 * @return 0:成功
 */
u8 bsp_uart_send_data(UART_DEV dev,u8* buf,u16 len)
{
    #if 1
    if(dev==WT_HSUART)
    return wt_2606B_hsuart_send_data(buf,len);
    else if(dev==WT_BLE_UART)
    return bsp_sample_ble_send_data(buf,len);
    else
    return wt_2606B_uart_send_data(dev,buf,len);
    #endif
}
/**
 * @[函数名称]bsp_uart_set_baud
 * @[功能]设置串口波特率
 * @param dev:串口设备号 baud:波特率
 * @return 0:成功
 */
u8 bsp_uart_set_baud(UART_DEV dev,u32 baud)
{
    return wt_2606B_uart_set_baud(dev,baud);
}
/**
 * @[函数名称]bsp_uart_get_baud
 * @[功能]获取串口波特率
 * @param dev:串口设备号
 * @return 波特率
 */
u32 bsp_uart_get_baud(UART_DEV dev)
{
    return uart_dev[dev]->baud;
}
/**
 * @[函数名称]bsp_uart_check_en
 * @[功能]获取设备使用情况
 * @param dev:串口设备号
 * @return 1：设备已使用 0：设备未使用
 */
u8 bsp_uart_check_en(UART_DEV dev)
{
    return uart_dev[dev]->en;
}
u8 bsp_uart_get_max_dev(void)
{
    return WT_UART_DEVMAX;
}
