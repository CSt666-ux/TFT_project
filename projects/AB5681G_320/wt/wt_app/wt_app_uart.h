#ifndef _WT_APP_UART_H_
#define _WT_APP_UART_H_
#include "include.h"
#define WT_USE_STANDAR

#define RECV_LEN_BYTE 1    //0:单字节长度  1:双字节长度
#define SPEECH_TWO_BYTE_LEN 0


typedef enum{
    WT_DISPLAY = 0X02,
    WT_BLE     = 0x05,
    WT_SPEEDCH = 0x06,
}WT_EXPAND;
typedef enum{
    WT_VER_INFO         = 0XC0,
    WT_MUSIC_INDEX_PLAY = 0XA0,
    WT_MUSIC_SET_VOL    = 0XAE,
    WT_VIDEO_INDEX      = 0xD0,
    WT_VIDEO_SPEED      = 0xD1,
    WT_VIDEO_PAUSE      = 0xD2,
    WT_SCREEN_CLEAR     = 0xD3,
    WT_QR_DISPLAY       = 0XD4,
    WT_SET_PWM_DUTY     = 0XD5,
    WT_SET_PWM_FREQ     = 0XD6,
    WT_TFT_BLK          = 0XD7,
    WT_SET_PIC_POS      = 0XD9,
    WT_VIDEO_SINGL      = 0XDA,
    WT_UPDATE_DATA      = 0XF0,
    WT_SET_BAUD         = 0xFB,
    WT_UPDATE_INFO      = 0XFD,
    WT_GET_UI_SIZE      = 0XFE,
}WT_COMMAND;


typedef enum{
    WT_TRANS_DATA_TO_BLE      =    0X01,
}WT_BLE_COMMAND;



void wt_app_uart_init(void);
void wt_app_uart_scan(void);
void app_send_ask(u8 expand,u8 cmd,u8 ans,u8 uart_dev);
void app_send_cmd(u8 uart_dev,u8 cmd,u8* data,u16 data_len);
#endif //_WT_APP_UART_H_
