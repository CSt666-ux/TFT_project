#include "app_uart_to_ble.h"
#include "bsp_sble.h"
#include "analyze_pro.h"
#include "global.h"
#include "wt_app_uart.h"

//#include "bsp_sble.h"
//#include "bsp_uart.h"
//#include "hub_uart.h"
//#include "hub_sble.h"
//#include "analyze_pro.h"


#ifdef __cplusplus
extern "C" {
#endif

//unsigned char hub_uart_tx_buf[1024] __attribute__((aligned(4)));
//unsigned char hub_ble_tx_buf[1024] __attribute__((aligned(4)));
//void app_uart_to_ble(void)
//{
//    static unsigned char cmd_buf[64] = {0};
//    extern void hub_uart_demo();
//    hub_uart_demo();
//
//    extern void hub_ble_demo();
//    hub_ble_demo();
//
//    printf("app_uart_to_ble init \n");
//
//    while(1){
//        #if   1
//        if(Analyze_WT_protocol_buf(&hub_uart_cbuf_rx_cbuf,cmd_buf)){
//            Process_protocol_cmd(hub_uart_tx_buf, cmd_buf, Send_WT_protocol_buf);
//        }
//        #else
//        {
//            if(cbuf_get_data_size(&hub_uart_cbuf_rx_cbuf) != 0x00){
//               /*********************************************************/
//               unsigned int buf_data_length = 0x00;
//               unsigned char ble_status = 0;
//               unsigned int ble_vaild_length = 0;
//               /*********************************************************/
//               buf_data_length = cbuf_get_data_size(&hub_uart_cbuf_rx_cbuf);
//               bsp_sample_ble_get_status(&ble_status);
//               bsp_sample_ble_get_tx_valid_len(&ble_vaild_length);
//               if(ble_status == BSP_BLE_ST_NOTIFY_IDICATE){
//                    if((ble_vaild_length != 0x00) && (ble_vaild_length <= buf_data_length)){
//                        unsigned int read_len = cbuf_read(&hub_uart_cbuf_rx_cbuf, hub_ble_tx_buf, ble_vaild_length);
//                        printf("ble_vaild_length = %d \n", ble_vaild_length);
//                        printf("buf_data_length = %d \n", buf_data_length);
//                        printf("a_read_len = %d \n", read_len);
//                        int ret = bsp_sample_ble_send_data(hub_ble_tx_buf, ble_vaild_length);
//                        printf("a_ret = %d \n",ret);
//                    }else if((ble_vaild_length != 0x00) && (ble_vaild_length >= buf_data_length)){
//                        unsigned int read_len = cbuf_read(&hub_uart_cbuf_rx_cbuf, hub_ble_tx_buf, buf_data_length);
//                        printf("ble_vaild_length = %d \n", ble_vaild_length);
//                        printf("buf_data_length = %d \n", buf_data_length);
//                        printf("b_read_len = %d \n", read_len);
//                        int ret = bt_ble_slave_send_api(hub_ble_tx_buf, buf_data_length);
//                        printf("b_ret = %d \n",ret);
//                    }
//               }else{
//                    //printf("ccc err! \n");
//               }
//            }
//        }
//        #endif
//    }
//}

/******************************************************************************************
 * @brief:
 *       协议解析函数
 *****************************************************************************************/
void Process_protocol_cmd(unsigned char tx_buf[], unsigned char cmd_buf[] ,
                          unsigned char (*Send_Callback_protocol_buf)(unsigned char tx_buf[], unsigned char data[], unsigned short data_length),unsigned char dev)
{
    char ret = 0x00;
    unsigned char  function_code = 0x00;
    unsigned char  cmd_code      = 0x00;
    unsigned short cmd_length    = 0x00;
    #if (USE_WT_UART_PROTOCOL == 1)
    {
        function_code =  cmd_buf[4];
        cmd_code      =  cmd_buf[5];
        cmd_length    = (cmd_buf[1] << 8) | cmd_buf[2];
        printf("function_code = %d, cmd_code = %d, cmd_length = %d \n",function_code,cmd_code,cmd_length);
    }
    #else
    {
        printf("no protocol! \n");
        return ;
    }
    #endif
    /***********************************
     * @brief:
     *       其他协议需要转换功能码和命令码
     * ********************************/
    switch(function_code)
    {
        case General_FUNCTION:

        break;
        case BLUETOOH_FUNCTION:
             printf("BLUETOOH_FUNCTION \n");
             switch(cmd_code){
                case CMD_DIRECT_TRANS:
                {
                    printf("CMD_DIRECT_TRANS \n");
//                  unsigned char ble_status = 0;
//                  unsigned int  ble_valid_send_length = 0;
                    unsigned char *data = 0;
                    unsigned int   data_length = 0;
                    // bsp_sample_ble_get_status(&ble_status);
                    // if(ble_status != BSP_BLE_ST_NOTIFY_IDICATE){
                    //     printf("no ccc err  = %d\n",ble_status);
                    //     ret = BSP_BLE_NO_WRITE_CCC;
                    // }
                    /*-----------  user code -------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        data = &cmd_buf[6];
                        data_length = (cmd_length - 6);
                    #else
                    //其他协议
                    #endif
                    /*--------------------------------------------------------------------*/
//                  bsp_sample_ble_get_tx_valid_len(&ble_valid_send_length);
//                  if(data_length <= ble_valid_send_length){
//                      bsp_sample_ble_send_data(data,data_length);
//                      ret = 0x00;
//                  }else{
//                      ret = 0x03;
//                      printf("wait, sending!!! valid_length = %d\n",ble_valid_send_length);
//                  }
                    ret = bsp_sample_ble_send_data(data,data_length);
                    /***********************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[16] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = ret;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_POWER:
                {
                    printf("CMD_BLE_POWER \n");
                    unsigned char ble_power = 0;
                    /*-----------  user code -------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        ble_power = cmd_buf[7];
                    #else
                    //补充代码
                    #endif
                    /*--------------------------------------------------------------------*/
                    if(ble_power == 1){
                        ret = bsp_sample_ble_init(NULL);
                    }else if(ble_power == 0){
                        ret = bsp_sample_ble_exit();
                    }
                    app_send_ask(WT_BLE,cmd_code,ret,dev);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[16] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = 0x00;             //预留
                        Callback_buf[Callback_length++] = ret;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_SET_NAME:
                {
                    printf("CMD_BLE_SET_NAME \n");
                    unsigned char *bt_set_name;
                    unsigned char  bt_set_name_length;
                    /*-----------  user code -------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        bt_set_name = &cmd_buf[7];
                        bt_set_name_length = (cmd_length - 7);
                        bt_set_name[bt_set_name_length] = 0x00;
                        bt_set_name_length += 1;
                    #else
                    //补充代码
                    #endif
                    /*--------------------------------------------------------------------*/
                    ret = bsp_sample_ble_set_ble_name(bt_set_name, bt_set_name_length);
                    app_send_ask(WT_BLE,cmd_code,ret,dev);
                    // bsp_sample_ble_send_data(data,data_length);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[16] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = 0x00; //保留
                        if(ret < 0x00) ret = 0x01;
                        Callback_buf[Callback_length++] = ret;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_GET_NAME:
                {
                    printf("CMD_BLE_GET_NAME \n");
                    unsigned char  bt_get_name[31];
                    unsigned char  bt_get_name_length;
                    bsp_sample_ble_get_ble_name((void *)bt_get_name, &bt_get_name_length);
                    printf("name = %s \n", bt_get_name);
                    app_send_cmd(dev,cmd_code,bt_get_name,bt_get_name_length);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = 0x00;
                        memcpy(&Callback_buf[Callback_length] , bt_get_name, bt_get_name_length);
                        Callback_length += bt_get_name_length;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_SET_ADV_ADDR:
                {
                    printf("CMD_BLE_SET_ADV_ADDR \n");
                    unsigned char  *bt_set_addr;
                    /*-----------  user code -------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        bt_set_addr = &cmd_buf[7];
                    #else
                    //补充代码
                    #endif
                    /*--------------------------------------------------------------------*/
                    ret = bsp_sample_ble_set_addr((void *)bt_set_addr);
                    app_send_ask(WT_BLE,cmd_code,ret,dev);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[16] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = 0x00; //保留
                        if(ret < 0x00) ret = 0x01;
                        Callback_buf[Callback_length++] = ret;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_GET_ADV_ADDR:
                {
                    printf("CMD_BLE_GET_ADV_ADDR \n");
                    unsigned char bt_get_addr[6];
                    ret = bsp_sample_ble_get_ble_addr(bt_get_addr);
                    // app_send_ask(WT_BLE,cmd_code,ret,dev);
                    app_send_cmd(dev,cmd_code,bt_get_addr,6);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = 0x00;
                        memcpy(&Callback_buf[Callback_length] , bt_get_addr, 6);
                        Callback_length += 6;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_SET_ADV_INTERVAL:
                {
                    printf("CMD_BLE_SET_ADV_ADDR \n");
                    unsigned short adv_interval_set;
                    /*-----------  user code -------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        adv_interval_set = cmd_buf[6] >> 8 | cmd_buf[7] ;
                        printf("adv_interval_set = %d \n", adv_interval_set);
                    #else
                    //补充代码
                    #endif
                    /*--------------------------------------------------------------------*/
                    ret = bsp_sample_ble_set_adv_interval(adv_interval_set);
                    app_send_ask(WT_BLE,cmd_code,ret,dev);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[16] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        if(ret < 0x00)  ret = 0x01;
                        Callback_buf[Callback_length++] = ret;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_GET_ADV_INTERVAL:
                {
                    printf("CMD_BLE_GET_ADV_INTERVAL \n");
                    unsigned short adv_interval_get;
                    ret = bsp_sample_ble_get_adv_interval(&adv_interval_get);
                    printf("adv_interval_get = %d \n",adv_interval_get);
                    unsigned char bt_get_adv[2];
                    bt_get_adv[0] = adv_interval_get >> 8;
                    bt_get_adv[1] = adv_interval_get & 0xFF;
                    // app_send_ask(WT_BLE,cmd_code,ret,dev);
                    app_send_cmd(dev,cmd_code,bt_get_adv,2);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = adv_interval_get >> 8;
                        Callback_buf[Callback_length++] = adv_interval_get & 0xFF;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_SET_ADV_TYPE:
                {
                    printf("CMD_BLE_SET_ADV_TYPE \n");
                    // unsigned char adv_type;
                    // unsigned char peer_info[6] = {0x00};
                    // /*-----------  user code -------------------------------------------*/
                    // #if (USE_WT_UART_PROTOCOL == 1)
                    //     adv_type = cmd_buf[6];
                    //     if(adv_type == 01){ //direct adv
                    //         memcpy(peer_info, &cmd_buf[7], 6);
                    //     }
                    // #else
                    // //补充代码
                    // #endif
                    // /*--------------------------------------------------------------------*/
                    // ret = bsp_sample_ble_set_adv_type(adv_type,peer_info);
                    // /*************************************************************************/
                    // //回码
                    // /*--------- user code ---------------------------------------------------*/
                    // #if (USE_WT_UART_PROTOCOL == 1)
                    //     unsigned char  Callback_buf[64] = {0x00};
                    //     unsigned short Callback_length = 0;
                    //     Callback_buf[Callback_length++] = function_code;
                    //     Callback_buf[Callback_length++] = cmd_code;
                    //     if(ret < 0x00) ret = 0x01;
                    //     Callback_buf[Callback_length++] = ret;
                    //     Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    // #else
                    // //其他协议
                    // #endif
                    // /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_GET_ADV_TYPE:
                {
                    printf("CMD_BLE_GET_ADV_INTERVAL \n");
                    // unsigned char adv_type_get;
                    // bsp_sample_ble_get_adv_type(&adv_type_get);
                    // /*************************************************************************/
                    // //回码
                    // /*--------- user code ---------------------------------------------------*/
                    // #if (USE_WT_UART_PROTOCOL == 1)
                    //     unsigned char  Callback_buf[64] = {0x00};
                    //     unsigned short Callback_length = 0;
                    //     Callback_buf[Callback_length++] = function_code;
                    //     Callback_buf[Callback_length++] = cmd_code;
                    //     Callback_buf[Callback_length++] = adv_type_get;
                    //     Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    // #else
                    // //其他协议
                    // #endif
                    // /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_SET_ADV_DATA:
                {
                    printf("CMD_BLE_SET_ADV_DATA \n");
                    unsigned char  *bt_set_adv_data;
                    unsigned char   bt_set_adv_data_length;
                    /*-----------  user code -------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                         bt_set_adv_data = &cmd_buf[6];
                         bt_set_adv_data_length = (cmd_length - 6);
                    #else
                    //补充代码
                    #endif
                    /*--------------------------------------------------------------------*/
                    ret = bsp_sample_ble_set_adv_data(bt_set_adv_data, bt_set_adv_data_length);
                    app_send_ask(WT_BLE,cmd_code,ret,dev);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = ret;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_GET_ADV_DATA:
                {
                    printf("CMD_BLE_GET_ADV_DATA");
                    unsigned char bt_get_adv_data[31];
                    unsigned char bt_get_adv_data_length;
                    bsp_sample_get_adv_data(bt_get_adv_data , &bt_get_adv_data_length);
                    app_send_cmd(dev,cmd_code,bt_get_adv_data,bt_get_adv_data_length);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        memcpy(&Callback_buf[Callback_length] , bt_get_adv_data, bt_get_adv_data_length);
                        Callback_length += bt_get_adv_data_length;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_SET_SERVICE_UUID:
                {
                    printf("CMD_BLE_SET_SERVICE_UUID \n");
                    unsigned char  service_uuid[2];
                    /*-----------  user code -------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                         service_uuid[0] = cmd_buf[6];
                         service_uuid[1] = cmd_buf[7];
                         printf("service_uuid = %d, %d, \n",service_uuid[0], service_uuid[1]);
                    #else
                    //补充代码
                    #endif
                    /*--------------------------------------------------------------------*/
                    ret = bsp_sample_ble_set_service_uuid(service_uuid , 2);
                    app_send_ask(WT_BLE,cmd_code,ret,dev);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_READ_SERVICE_UUID:
                {
                    printf("CMD_BLE_READ_SERVICE_UUID \n");
                    unsigned char service_uuid[2];
                    bsp_sample_ble_get_service_uuid(service_uuid , 2);
                    printf("service_uuid = %d, %d, \n",service_uuid[0], service_uuid[1]);
                    app_send_cmd(dev,cmd_code,service_uuid,2);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = service_uuid[0];
                        Callback_buf[Callback_length++] = service_uuid[1];
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_SET_NOTIFT_UUID:
                {
                    printf("CMD_BLE_SET_NOTIFT_UUID \n");
                    unsigned char  notify_uuid[2];
                    /*-----------  user code -------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                         notify_uuid[0] = cmd_buf[6];
                         notify_uuid[1] = cmd_buf[7];
                         printf("notify_uuid = %d, %d, \n",notify_uuid[0], notify_uuid[1]);
                    #else
                    //补充代码
                    #endif
                    /*--------------------------------------------------------------------*/
                    ret = bsp_sample_ble_set_notify_uuid(notify_uuid , 2);
                    app_send_ask(WT_BLE,cmd_code,ret,dev);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_READ_NOTIFT_UUID:
                {
                    printf("CMD_BLE_READ_NOTIFT_UUID \n");
                    unsigned char notify_uuid[2];
                    bsp_sample_ble_get_notify_uuid(notify_uuid , 2);
                    printf("notify_uuid = %d, %d, \n",notify_uuid[0], notify_uuid[1]);
                    app_send_cmd(dev,cmd_code,notify_uuid,2);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = notify_uuid[0];
                        Callback_buf[Callback_length++] = notify_uuid[1];
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_SET_WRITE_UUID:
                {
                    printf("CMD_BLE_SET_WRITE_UUID \n");
                    unsigned char  write_uuid[2];
                    /*-----------  user code -------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                         write_uuid[0] = cmd_buf[6];
                         write_uuid[1] = cmd_buf[7];
                         printf("write_uuid = %d, %d, \n",write_uuid[0], write_uuid[1]);
                    #else
                    //补充代码
                    #endif
                    /*--------------------------------------------------------------------*/
                    ret = bsp_sample_ble_set_write_uuid(write_uuid , 2);
                    app_send_ask(WT_BLE,cmd_code,ret,dev);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_READ_WRITE_UUID:
                {
                    printf("CMD_BLE_READ_WRITE_UUID \n");
                    unsigned char write_uuid[2];
                    ret = bsp_sample_ble_get_write_uuid(write_uuid , 2);
                    printf("write_uuid = %d, %d, \n",write_uuid[0], write_uuid[1]);
                    app_send_ask(WT_BLE,cmd_code,ret,dev);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = write_uuid[0];
                        Callback_buf[Callback_length++] = write_uuid[1];
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_SET_TX_POWER:
                {
                    printf("CMD_BLE_SET_TX_POWER \n");
                    unsigned char  set_tx_power;
                    /*-----------  user code -------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                         set_tx_power = cmd_buf[7];
                    #else
                    //补充代码
                    #endif
                    /*--------------------------------------------------------------------*/
                    ret = bsp_sample_ble_set_tx_power(set_tx_power);
                    app_send_ask(WT_BLE,cmd_code,ret,dev);
                    /*************************************************************************/
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = 0x00;
                        if(ret < 0) ret = 0x01;
                        Callback_buf[Callback_length++] = ret;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_GET_TX_POWER:
                {
                    printf("CMD_BLE_GET_TX_POWER");
                    unsigned char get_tx_power;
                    bsp_sample_ble_get_tx_power(&get_tx_power);
                    app_send_cmd(dev,cmd_code,get_tx_power,1);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = 0x00;
                        Callback_buf[Callback_length++] = get_tx_power;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_DISCONNECT:
                {
                    printf("CMD_BLE_DISCONNECT");
                    unsigned char connect_state;
                    bsp_sample_get_ble_connect_states(&connect_state);
                    if (connect_state)
                    {
                        ret = bsp_sample_ble_disconnect();
                    }else{
                        ret = 1;
                    }
                    app_send_ask(WT_BLE,cmd_code,ret,dev);
                    /*************************************************************************/
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = 0x00;
                        Callback_buf[Callback_length++] = ret;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                #if 0
                case CMD_BLE_CLEAR_PAIR_MSG:
                {
                    printf("CMD_BLE_CLEAR_PAIR_MSG");
                    bsp_sample_ble_clear_pair_msg();
                    /*************************************************************************/
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = 0x00;
                        Callback_buf[Callback_length++] = ret;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;

                case CMD_BLE_GET_RSSI:
                {
                    printf("CMD_BLE_GET_RSSI");
                    char get_rssi;
                    bsp_sample_ble_get_rssi(&get_rssi);
                    //printf("get_rssi = %d ,%x\n",get_rssi,get_rssi);
                    if(get_rssi & 0x80){
                        get_rssi = (~get_rssi + 1) & 0xFF;
                        get_rssi = get_rssi | 0x80;
                        //printf("get_rssi = %d ,%x\n",get_rssi,get_rssi);
                    }
                    /*************************************************************************/
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[64] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = 0x00;
                        Callback_buf[Callback_length++] = get_rssi;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                #endif
                case CMD_BLE_SET_ADV_ENABLE:
                {
                    printf("CMD_BLE_SET_ADV_ENABLE \n");
                    unsigned char  set_adv_enable;
                    /*-----------  user code -------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        set_adv_enable = cmd_buf[6];
                    #else
                    //补充代码
                    #endif
                    /*--------------------------------------------------------------------*/
                    ret = bsp_sample_ble_adv_enable(set_adv_enable);
                    app_send_ask(WT_BLE,cmd_code,ret,dev);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[16] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        if(ret < 0x00) ret = 0x01;
                        Callback_buf[Callback_length++] = ret;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
                case CMD_BLE_GET_ADV:
                {
                    printf("CMD_BLE_GET_ADV_ENABLE");
                    unsigned char adv_state;
                    bsp_sample_get_ble_adv_states(&adv_state);
                    app_send_cmd(dev,cmd_code,adv_state,1);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[16] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = adv_state;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                case CMD_BLE_GET_CONNECT_STATUS:
                {
                    printf("CMD_BLE_GET_CONNECT_STATUS");
                    unsigned char connect_state;
                    bsp_sample_get_ble_connect_states(&connect_state);
                    app_send_cmd(dev,cmd_code,connect_state,1);
                    /*************************************************************************/
                    //回码
                    /*--------- user code ---------------------------------------------------*/
                    #if (USE_WT_UART_PROTOCOL == 1)
                        unsigned char  Callback_buf[16] = {0x00};
                        unsigned short Callback_length = 0;
                        Callback_buf[Callback_length++] = function_code;
                        Callback_buf[Callback_length++] = cmd_code;
                        Callback_buf[Callback_length++] = connect_state;
                        Send_Callback_protocol_buf(tx_buf,Callback_buf,Callback_length);
                    #else
                    //其他协议
                    #endif
                    /*-----------------------------------------------------------------------*/
                    return;
                }
                break;
            }
        break;
        default:;break;
    }
}


#ifdef __cplusplus
}
#endif


