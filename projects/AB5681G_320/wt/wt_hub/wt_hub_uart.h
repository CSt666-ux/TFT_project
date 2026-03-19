#ifndef _WT_HUB_UART_H_
#define _WT_HUB_UART_H_
#include "include.h"
#include "wt/wt_global_usage.h"
typedef void (*hub_cb_func)(u8* buf,u16 len);
typedef struct {
    u8 dev:2;
    u8 mode:1;
    u8 tx;
    u8 rx;
    u32 baud;
    hub_cb_func hub_cb;
}wt_hub_uart_t;
u8 hub_uart_init(wt_hub_uart_t* handle);
u8 hub_uart_send_data(u8 dev,u8* buff,u16 len);
u8 hub_ble_send_data(u8* buff,u16 len);
u8 hub_uart_set_baud(u8 dev,u32 baud);
u8 hub_test(void* t);



#endif//_WT_HUB_UART_H_
