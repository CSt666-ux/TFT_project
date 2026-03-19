#ifndef WT_BSP_UART_H
#define WT_BSP_UART_H
#include "include.h"
#include "wt/wt_global_usage.h"

#define UART_DEV_MAX 3

typedef void (*bsp_isr_cb)(u8* buf,u16 len);
typedef struct bsp_uart_data_t
{
    u8  en; //当前驱动有没有使用
    u8  dev;//串口设备号
    u8  mode;//0：单线 1：双线
    u8  tx_pin;
    u8  rx_pin;
    u32   baud;
    bsp_isr_cb cb;//回调函数
}bsp_uart_data_t;

u8 bsp_uart_dev_open(UART_DEV dev,bsp_uart_data_t* arg);//打开串口
u8 bsp_uart_send_data(UART_DEV dev,u8* buf,u16 len);//发送数据
u8 bsp_uart_set_baud(UART_DEV dev,u32 baud);//设置串口波特率
u32 bsp_uart_get_baud(UART_DEV dev);//获取当前波特率
u8 bsp_uart_check_en(UART_DEV dev);//检测串口是否已使用
u8 bsp_uart_get_max_dev(void);


#endif//WT_BSP_UART_H
