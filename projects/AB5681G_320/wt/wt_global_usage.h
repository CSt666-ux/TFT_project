/*================================================================================
  @function 存放程序需要每个层级需要用到的变量
  @Date  2024-11-14 13:54:24
  @LastEditTime  2025-09-08 16:05:19
  @LastEditors  Alick
  @Description
  @Version  V1.0
================================================================================*/
#ifndef _WT_GLOBAL_USAGE_H_
#define _WT_GLOBAL_USAGE_H_
#include "include.h"

/*-----------------------------------------------------------串口引脚及设备号-----------------------------------------------------------
**---------------------------------------------------------------------------------------------------------------------------------------*/
//串口引脚
typedef enum{
    WT_UART_NONE = 0,
    WT_UART0_TX_PB3,         //uart0 TX
    WT_UART0_TX_PA1,
    WT_UART0_TX_PA3,
    WT_UART0_TX_PE3,
    WT_UART0_TX_PE5,
    WT_UART0_TX_PE7,
    WT_UART0_TX_PF5,
    WT_UART0_TX_VUSB,

    WT_UART0_RX_PB4,         //uart0 RX
    WT_UART0_RX_PA0,
    WT_UART0_RX_PA2,
    WT_UART0_RX_PE2,
    WT_UART0_RX_PE4,
    WT_UART0_RX_PE6,
    WT_UART0_RX_NONE0,
    WT_UART0_RX_NONE1,

    WT_HSUART_TX_PA1,        //hs_uart TX
    WT_HSUART_TX_PA7,
    WT_HSUART_TX_PB1,
    WT_HSUART_TX_PB3,
    WT_HSUART_TX_PE0,
    WT_HSUART_TX_PE3,
    WT_HSUART_TX_PF5,
    WT_HSUART_TX_VUSB,

    WT_HSUART_RX_PA1,        //hs_uart RX
    WT_HSUART_RX_PA7,
    WT_HSUART_RX_PB1,
    WT_HSUART_RX_PB3,
    WT_HSUART_RX_PE0,
    WT_HSUART_RX_PE3,
    WT_HSUART_RX_PF5,
    WT_HSUART_RX_VUSB,

    WT_UART1_TX_VUSB,        //uart1 TX
    WT_UART1_TX_PA5,
    WT_UART1_TX_PA7,
    WT_UART1_TX_PB1,
    WT_UART1_TX_PB7,
    WT_UART1_TX_PE0,
    WT_UART1_TX_PF0,
    WT_UART1_TX_PF2,

    WT_UART1_RX_NONE,    //uart1 RX
    WT_UART1_RX_PA4,
    WT_UART1_RX_PA6,
    WT_UART1_RX_PB0,
    WT_UART1_RX_PB6,
    WT_UART1_RX_PE1,
    WT_UART1_RX_PF1,
    WT_UART1_RX_PF3,

    WT_UART_MAX,
}WT_UART_PIN;
//串口设备号
typedef enum{
    WT_UART0 = 0,
    WT_HSUART,
    WT_UART1,
    WT_BLE_UART,
    WT_UART_DEVMAX,
}UART_DEV;


//-----------IO Port---------
#define OUTPUT 0
#define INPUT  1
typedef enum{
    WT_GPIOA = 0,
    WT_GPIOB ,
    WT_GPIOE ,
    WT_GPIOF ,
    WT_GPIO_MAX,
}WT_IO_PORT;

#endif //_WT_GLOBAL_USAGE_H_
