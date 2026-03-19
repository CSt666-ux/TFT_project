#ifndef _BSP_PATCH_WT2606_H_
#define _BSP_PATCH_WT2606_H_

#if 1
#include "include.h"

#endif
//------------------uart-----------------//
#include "wt/wt_bsp/hard/wt_bsp_uart.h"
u8 wt_2606B_uart_dev_open(UART_DEV dev,bsp_uart_data_t* arg);
u8 wt_2606B_hsuart_send_data(u8* buff,u16 len);//高速串口发送数据
u8 wt_2606B_uart_send_data(UART_DEV dev,u8* buf,u16 len);//普通串口发送数据
u8 wt_2606B_uart_set_baud(UART_DEV dev,u32 baud);//设置波特率




#endif//_BSP_PATCH_WT2606_H_
