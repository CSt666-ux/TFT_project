#ifndef __BSP_SBLE_H__
#define __BSP_SBLE_H__


#include "wt_project_cfg.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BSP_BLE_SUCCEED   0X00
#define BSP_BLE_FAILED    0X01


#if (USE_BSP_HARD_BLE == 1)
typedef enum {
    BSP_BLE_ST_NULL = 0,
    BSP_BLE_ST_INIT_OK,                  //协议栈初始化ok
    BSP_BLE_ST_IDLE,                     //关闭广播或扫描状态
    BSP_BLE_ST_CONNECT,                  //链路刚连上
    BSP_BLE_ST_SEND_DISCONN,             //发送断开命令，等待链路断开
    BSP_BLE_ST_DISCONN,                  //链路断开状态
    BSP_BLE_ST_CONNECT_FAIL,             //连接失败
    BSP_BLE_ST_CONNECTION_UPDATE_OK,     //更新连接参数完成

    BSP_BLE_ST_ADV ,                     //设备处于广播状态
    BSP_BLE_ST_NOTIFY_IDICATE,           //设备已连上,允许发数(已被主机使能通知)

    BSP_BLE_ST_SCAN ,                    //设备处于搜索状态
    BSP_BLE_ST_CREATE_CONN,              //发起设备连接
    BSP_BLE_ST_SEND_CREATE_CONN_CANNEL,  //取消发起设备连接
    BSP_BLE_ST_SEARCH_COMPLETE,          //链路连上，已搜索完profile，可以发送数据操作

    BSP_BLE_ST_SEND_STACK_EXIT ,         //发送退出协议栈命令，等待完成
    BSP_BLE_ST_STACK_EXIT_COMPLETE,      //协议栈退出成功
} BSP_ble_state_e;


typedef enum{
    BSP_BLE_NO_ERROR = 0,
    BSP_BLE_BUFF_FULL = 0x01,       //buffer 满，会丢弃当前发送的数据包
    BSP_BLE_OPERATION_ERROR,        //操作错误
    BSP_BLE_IS_DISCONN,             //链路已断开
    BSP_BLE_NO_WRITE_CCC,           //主机没有 write Client Characteristic Configuration
}BSP_ble_send_state_e;

char bsp_sample_ble_init(void (* user_callback)(unsigned char *buf, unsigned int len));
char bsp_sample_ble_exit();
char bsp_sample_ble_adv_enable(unsigned char adv_enable);
char bsp_sample_get_ble_adv_states(unsigned char *adv_states);
char bsp_sample_get_ble_connect_states(unsigned char *connect_states);;
//char bsp_sample_ble_get_tx_valid_len(unsigned int *argc);
char bsp_sample_ble_send_data(unsigned char *buf, unsigned int len);
//char bsp_sample_ble_get_status(unsigned char *argc);
char bsp_sample_ble_set_adv_data(unsigned char *buf, unsigned int len);
char bsp_sample_get_adv_data(unsigned char *buf, unsigned char *length);
char bsp_sample_ble_set_ble_name(unsigned char *name_buf, unsigned int len);
char bsp_sample_ble_get_ble_name(void *name_buf,unsigned char *len);
char bsp_sample_ble_get_ble_addr(unsigned char *addr);
char bsp_sample_ble_disconnect();

char bsp_sample_ble_set_addr(void *addr);
char bsp_sample_ble_set_adv_interval(unsigned short interval);
char bsp_sample_ble_get_adv_interval(unsigned short *user_interval);
//char bsp_sample_ble_set_adv_type(unsigned char type,unsigned char *peer_info);
//char bsp_sample_ble_get_adv_type(unsigned char *user_adv_type);
char bsp_sample_ble_set_tx_power(unsigned char tx_power);
//char bsp_sample_ble_get_tx_power(unsigned char *user_tx_power);
char bsp_sample_ble_request_change_MTU(unsigned short mtu);
char bsp_sample_ble_get_MTU(unsigned short *mtu);
//char bsp_sample_ble_clear_pair_msg();
//char bsp_sample_ble_get_rssi(char *user_rssi);

char bsp_sample_ble_set_service_uuid(unsigned char *buf, unsigned char length);
char bsp_sample_ble_get_service_uuid(unsigned char *buf, unsigned char length);

#endif


#ifdef __cplusplus
}
#endif

#endif
