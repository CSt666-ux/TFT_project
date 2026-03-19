#ifndef __APP_UART_TO_BLE_H__
#define __APP_UART_TO_BLE_H__

#ifdef __cplusplus
extern "C" {
#endif
/*************************************************** */

enum {
    General_FUNCTION  =  0X00,
    BLUETOOH_FUNCTION =  0X05,
};

enum {
    CMD_DIRECT_TRANS            =  0X02,
    //0X03 透传数据接收
    CMD_BLE_POWER               =  0X04,
    CMD_BLE_SET_NAME            ,
    CMD_BLE_GET_NAME            ,
    CMD_BLE_SET_ADV_ADDR        ,
    CMD_BLE_GET_ADV_ADDR        ,
    CMD_BLE_SET_ADV_INTERVAL    ,
    CMD_BLE_GET_ADV_INTERVAL    ,
    CMD_BLE_SET_ADV_TYPE        ,
    CMD_BLE_GET_ADV_TYPE        ,
    /***********************************
    *@brief：
    *       设置服务UUID，2606B支持
    ***********************************/
    CMD_BLE_SET_SERVICE_UUID    ,
    CMD_BLE_READ_SERVICE_UUID   ,
    CMD_BLE_SET_NOTIFT_UUID     ,
    CMD_BLE_READ_NOTIFT_UUID    ,
    CMD_BLE_SET_WRITE_UUID      ,
    CMD_BLE_READ_WRITE_UUID     ,
    /**********************************/
    CMD_BLE_SET_ADV_DATA        ,
    CMD_BLE_GET_ADV_DATA        ,
    CMD_BLE_SET_TX_POWER        ,
    CMD_BLE_GET_TX_POWER        ,
    /***********************************
    *@brief：
    *       密码，暂不支持
    ***********************************/
    /***********************************
    *@brief：
    *       动态MTU，暂不支持，主机能改变
    ***********************************/
    CMD_BLE_DISCONNECT          ,
    CMD_BLE_GET_CONNECT_STATUS  ,
    //清除配对信息
    //CMD_BLE_CLEAR_PAIR_MSG    ,
    //CMD_BLE_GET_RSSI          ,
    CMD_BLE_SET_ADV_ENABLE      ,
    CMD_BLE_GET_ADV             ,
    CMD_BLE_REPORT_CONNECT      ,
    CMD_BLE_REPORT_DISCONNECT   ,
    

};

/*************************************************** */
#ifdef __cplusplus
}
#endif
#endif