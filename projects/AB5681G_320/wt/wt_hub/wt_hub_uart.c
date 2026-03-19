#include "wt_hub_uart.h"
#include "wt/wt_bsp/hard/wt_bsp_uart.h"

#define HUB_UART_LOG_EN     1
#if HUB_UART_LOG_EN
#define HUB_UART_LOG(x,...)      printf("[WT_HUB_UART]"x"\n",##__VA_ARGS__)
#else
#define HUB_UART_LOG(...)
#endif


#define HUB_BUF_LEN 512
u8 hub_uart_rx_buff[WT_UART_DEVMAX][HUB_BUF_LEN];
bsp_uart_data_t uart_handle[WT_UART_DEVMAX]={0};


u8 hub_uart_init(wt_hub_uart_t* handle)
{
    if(handle->dev>=WT_UART_DEVMAX)
    {
        HUB_UART_LOG("dev err\n");
        return 1;
    }
    if(uart_handle[handle->dev].en)
    {
        HUB_UART_LOG("dev is busy\n");
        return 2;
    }
    uart_handle[handle->dev].dev  =handle->dev;
    uart_handle[handle->dev].mode =handle->mode;
    uart_handle[handle->dev].tx_pin =handle->tx;
    uart_handle[handle->dev].rx_pin =handle->rx;
    uart_handle[handle->dev].baud =handle->baud;
    uart_handle[handle->dev].cb   =handle->hub_cb;

    bsp_uart_dev_open(handle->dev,&uart_handle[handle->dev]);
    return 0;
}


u8 hub_uart_send_data(u8 dev,u8* buff,u16 len)
{
    if(dev>=WT_UART_DEVMAX)
    {
        HUB_UART_LOG("dev err\n");
        return 1;
    }
    if(!uart_handle[dev].en && dev != WT_BLE_UART)
    {
        HUB_UART_LOG("dev is not init\n");
        return 2;
    }
    bsp_uart_send_data(dev,buff,len);
    return 0;
}


u8 hub_ble_send_data(u8* buff,u16 len)
{

    //delay_5ms(4);


    //printf("handle = %d \n",ble_gatt_get_client_config(3));
    //printf("handle = %d \n",ble_gatt_get_client_config(4));
    extern int app_protocol_tx(u8 *buf, u8 len);
    return app_protocol_tx(buff, len);
}


u8 hub_uart_set_baud(u8 dev,u32 baud)
{
    if(dev>=WT_UART_DEVMAX)
    {
        HUB_UART_LOG("dev err\n");
        return 1;
    }
    if(!bsp_uart_check_en(dev))
    {
        HUB_UART_LOG("dev is not used\n");
        return 1;
    }
    bsp_uart_set_baud(dev,baud);
    return 0;
}
u8 hub_test(void* t)
{

    return 0;
}


