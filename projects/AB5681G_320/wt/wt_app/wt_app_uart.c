#include "wt_app_uart.h"
#include "wt_hub_cbuf.h"
#include "wt_hub_uart.h"
#include "wt_hub_ui.h"
#include "wt_global_usage.h"
#include "wt_hub_update.h"
#include "wt_pic_list.h"
#include "wt_hub_tmr.h"
#include "wt_hub_music.h"
#include "analyze_pro.h"
#include "func.h"
#define APP_UART_LOG_EN     0
#if APP_UART_LOG_EN
#define APP_UART_LOG(x,...)      printf("[WT_APP_UART]"x"\n",##__VA_ARGS__)
#else
#define APP_UART_LOG(...)
#endif

const char ver_id[]= "WTC250819-C0-P001D1.00";
#define UART_RX_BUF_LEN 550
u8 uart_master_rx_buf[UART_RX_BUF_LEN]={0};//存放主控指令的buff
u8 uart_master_cbuf[UART_RX_BUF_LEN]={0};//接收主控指令的buff
u8* buff_m = NULL;
hub_cbuf_t u_mas_t;

#define UART_BLE_BUF_LEN 1024
u8 uart_ble_chip_rx_buf[UART_BLE_BUF_LEN]={0};//存放蓝牙指令的buff
u8 uart_ble_chip_cbuf[UART_BLE_BUF_LEN]={0};//接收蓝牙指令的buff
u8* buff_b = NULL;
hub_cbuf_t u_ble_t;

#define UART_SPEECH_BUF_LEN 550
u8 uart_speech_chip_rx_buf[UART_SPEECH_BUF_LEN]={0};//存放识别芯片指令的buff
u8 uart_speech_chip_cbuf[UART_SPEECH_BUF_LEN]={0};//接收识别芯片指令的buff
u8* buff_s = NULL;
hub_cbuf_t u_spe_t;


u8 rec_time_out = 0;
u8 rec_from = 0;
u16 update_time_out = 0;

//uart_trans
#define UART_BLE_TRANS_TX_BUF 512
u8 uart_trans_tx_cbuf[UART_BLE_TRANS_TX_BUF] = {0};
hub_cbuf_t u_trans_tx;
u8* buff_trans_tx;


#define UART_BLE_TRANS_RX_BUF 512
u8 uart_trans_rx_cbuf[UART_BLE_TRANS_RX_BUF] = {0};
hub_cbuf_t u_trans_rx;
u8* buff_trans_rx;

u8 uart_trans_backpack_buf[16];
u8 uart_trans_ble_to_tx_buf[550];
#define UPDATE_TIME_OUT 5000//2000 //超时时间单位ms，最大255


// extern
//extern compo_form_t* func_wt_form_create(void);

///---------------------------callback-----------------------------
AT(.com_text.wt_uart_cb)
void hsuart_cb(u8* buf,u16 len)
{
    hub_cbuf_write(&u_mas_t,buf,len);
}

AT(.com_text.wt_uart_cb)
void uart1_cb(u8* buf,u16 len)
{
   hub_cbuf_write(&u_spe_t,buf,len);
   rec_time_out=0;
}
///---------------------------callback-----------------------------


//-------------------UI---------------------
u16 cur_up_ui_index = 0;
void wt_ui_update_err(u16 index,u8 status)
{
    wt_ui_err[index]=status;
    os_spiflash_erase(FLASH_SECTOR1_ADDR);
    os_spiflash_program(wt_ui_err,FLASH_SECTOR1_ADDR,UI_MAX);
}
void set_wt_ui_err(u8 status)
{
    APP_UART_LOG("set_wt_ui_err");
    memset(wt_ui_err,status,UI_MAX);
    os_spiflash_erase(FLASH_SECTOR1_ADDR);
    os_spiflash_program(wt_ui_err,FLASH_SECTOR1_ADDR,UI_MAX);
}
//-------------------UI---------------------

void wt_first_power(void)
{
    u8 first_power = 0;
    os_spiflash_read(&first_power,FLASH_ADDRESS_DATA_ADDR,1);
    if(first_power == 0xff)
    {
        APP_UART_LOG("FIRST POWER");
        first_power = 1;
        memset(wt_ui_err,1,UI_MAX);
        os_spiflash_erase(FLASH_SECTOR1_ADDR);
        os_spiflash_program(wt_ui_err,FLASH_SECTOR1_ADDR,UI_MAX);
        os_spiflash_erase(FLASH_ADDRESS_DATA_ADDR);
        os_spiflash_program(&first_power,FLASH_ADDRESS_DATA_ADDR,1);

    }
    else
    {
        os_spiflash_read(wt_ui_err,FLASH_SECTOR1_ADDR,UI_MAX);
//      APP_UART_R(wt_ui_err,UI_MAX);
    }

}
enum {IDLE,DEBOUNCE,PRESEE,RAISE,SHORT,LONG}KEY_STATUS;
void wt_key_init(void)
{
    GPIOEPD &= ~BIT(6);
    GPIOEPU &= ~BIT(6);
    GPIOEFEN &= ~BIT(6);
    GPIOEDE  |= BIT(6);
    GPIOEDIR  |= BIT(6);
    GPIOEPU  |= BIT(6);
}
#define DEBOUNCE_TIME 50
#define SHORT_PRESEE_TIME 50
#define LONG_PRESEE_TIME 1000
#define KEY_DOWN  ((GPIOE & BIT(6))==0)
#define KEY_UP  ((GPIOE & BIT(6)))

u8 pic_key_index = 0;
u8 key_flag = 0;
u16 key_time = 0;
u8 key_status = IDLE;
void wt_key_scan(void)
{
    switch(key_status)
    {
        case IDLE:
            if(KEY_DOWN)
            {
                key_status = DEBOUNCE;
                key_time = 0;
            }
            break;
        case DEBOUNCE:
            if(key_time>DEBOUNCE_TIME)
            {
                if(KEY_DOWN)
                {
                    key_status = PRESEE;
                    key_time = 0;
                }
                else
                {
                    key_status = IDLE;
                }
            }
            break;
        case PRESEE:
            if(KEY_UP)
            {
                key_status = RAISE;
            }
            break;
        case RAISE:
            if(key_time<LONG_PRESEE_TIME && KEY_UP)
            {
                key_status = SHORT;
            }
            else if(key_time>LONG_PRESEE_TIME)
            {
                key_status = LONG;
            }
            break;
        case SHORT:
            key_flag = 1;
            key_status = IDLE;
            extern void key_change_pic(void);
            key_change_pic();
            break;
        case LONG:
            key_flag = 2;
            key_status = IDLE;
            break;
    }
}
void key_change_pic(void)
{
    static index = 2;
    if(key_flag != 1) return;
    key_flag=0;
    GPIOF |= BIT(1);
    hub_ui_t.wt_display(index,8,P_NORMAL,0);
    index = index == ui_total ? 1 : index+1;
}

AT(.text.wt.uart)
void wt_app_uart_init(void)
{
    APP_UART_LOG("%s",__func__);
    wt_key_init();
    bsp_pwm_freq_set(1000);
    bsp_pwm_duty_set(GPIO_PB5,0,0);
    bsp_pwm_duty_set(GPIO_PB6,0,0);
    bsp_pwm_duty_set(GPIO_PB7,0,0);

    hub_cbuf_init(&u_mas_t,0,uart_master_cbuf,UART_RX_BUF_LEN,"hsuart");
//  hub_cbuf_info(&u_mas_t);
    hub_cbuf_init(&u_spe_t,1,uart_speech_chip_cbuf,UART_SPEECH_BUF_LEN,"uart1");
//  hub_cbuf_info(&u_spe_t);
    hub_cbuf_init(&u_ble_t,2,uart_ble_chip_cbuf,UART_BLE_BUF_LEN,"ble");

    hub_cbuf_init(&u_trans_tx, 3, uart_trans_tx_cbuf, UART_BLE_TRANS_TX_BUF, "uart_tx");
    hub_cbuf_init(&u_trans_rx, 4, uart_trans_rx_cbuf, UART_BLE_TRANS_RX_BUF, "uart_rx");

    wt_hub_uart_t handle;
    handle.dev = WT_HSUART;
    handle.baud = 115200;
    handle.mode = 1;
    handle.rx = WT_HSUART_RX_PE3;
    handle.tx = WT_HSUART_TX_PF5;
    handle.hub_cb = hsuart_cb;
    hub_uart_init(&handle);

    handle.dev = WT_UART1;
    handle.baud = 115200;
    handle.mode = 1;
    handle.rx = WT_UART1_RX_PF3;
    handle.tx = WT_UART1_TX_PF2;
    handle.hub_cb = uart1_cb;
    hub_uart_init(&handle);

    wt_hub_tmr_init(HW_TIMER2,1000);
    hub_tmr_t[HW_TIMER2].register_var(HW_TIMER2,&rec_time_out);
    hub_tmr_t[HW_TIMER2].register_var(HW_TIMER2,&key_time);
    hub_tmr_t[HW_TIMER2].register_var(HW_TIMER2,&update_time_out);
    hub_tmr_t[HW_TIMER2].register_var(HW_TIMER2,&hub_ui_t.push_mode.cnt);

    wt_first_power();
    hub_music_init();
    wt_hub_ui_init();
    get_ui_bin_info();

   // hub_ui_t.wt_display(1,8,0,0);
}
//判断是否是本地指令
u8 wt_app_cmd_compare(u8 cmd)
{
    switch(cmd)
    {
        case WT_DISPLAY:
        case WT_BLE:
        case WT_SPEEDCH:
            return 1;
        default:
            return 0;
    }
}
typedef enum{
    PACK_HEAD,
    PACK_LEN,
    PACK_DATA,
    PACK_CRC,
    PACK_TAIL,
    PACK_END,
}UART_RECV_STATUS;
#if SPEECH_TWO_BYTE_LEN
u16 app_uart_data_analysis(hub_cbuf_t* cbuf_t,u8* buff,u16 len)
{
    APP_UART_LOG("app_uart_data_analysis");
    u16 i = 0;
    u16 data_len = 0;
    u8 crc = 0;
    u8 data[2];
    u8 check_step=PACK_HEAD;
    u8* buff_temp = buff;
    while(1)
    {
        switch(check_step)
        {
            case PACK_HEAD:
//                APP_UART_LOG("PACK_HEAD");
                hub_cbuf_read(cbuf_t,data,1);
                if(data[0] != 0x7e)
                {
                    return 0;
                }
                buff_temp[0] = data[0];
                buff_temp++;
                len--;
                check_step = PACK_LEN;
                break;

            case PACK_LEN:
//                APP_UART_LOG("PACK_LEN");
                #if RECV_LEN_BYTE
                hub_cbuf_read(cbuf_t,data,2);
                data_len = ((data[0]<<8)|data[1]);
                if(len<=data_len)
                {
                    return 0;
                }
                buff_temp[0] = data[0];
                buff_temp[1] = data[1];
                buff_temp+=2;
                len-=2;
                #else
                hub_cbuf_read(cbuf_t,data,1);
                data_len = data[0];
                if(len<=data_len) return 0;
                buff_temp[0] = data[0];
                buff_temp++;
                len--;
                #endif
                check_step = PACK_DATA;
                break;
            case PACK_DATA:
//                APP_UART_LOG("PACK_DATA");
                #if RECV_LEN_BYTE
                hub_cbuf_read(cbuf_t,buff_temp,data_len-3);
                #else
                hub_cbuf_read(cbuf_t,buff_temp,data_len-2);
                #endif
                check_step =  PACK_CRC;
                break;

            case PACK_CRC:
//                APP_UART_LOG("PACK_CRC");
                #if RECV_LEN_BYTE
                for(i = 0; i<data_len-3 ;i++)
                {
                    crc += buff_temp[i];
                }
                crc += (((data_len>>8)&0xff)+(data_len&0xff));
                buff_temp += (data_len-3);
                #else
                for(i = 0; i<data_len-2 ;i++)
                {
                    crc += buff_temp[i];
                }
                crc += data_len;
                buff_temp += (data_len-2);
                #endif
                hub_cbuf_read(cbuf_t,data,1);
                if(data[0]!= crc)
                {
                    return 0;
                }
                buff_temp[0] = crc;
                buff_temp++;
                check_step = PACK_TAIL;
                break;
            case PACK_TAIL:
//                APP_UART_LOG("PACK_TAIL");
                hub_cbuf_read(cbuf_t,data,1);
                if(data[0]!= 0xEF)
                {
                    return 0;
                }
                buff_temp[0] = data[0];
                check_step = PACK_END;
                break;
            case PACK_END:
//                APP_UART_LOG("PACK_END");
                return (data_len+2);
                break;
            default:
                break;
        }
    }
}
u16 wt_app_trans_msg(void)
{

    u16 cbuf_data_num = u_spe_t.wdata;
    u16 check_result = 0;
    bool trans_flag = 0;
    if(cbuf_data_num&&(rec_time_out>5))
    {
        APP_UART_LOG("wt_app_trans_msg");
        check_result = app_uart_data_analysis(&u_spe_t,uart_speech_chip_rx_buf,cbuf_data_num);
//        APP_UART_LOG("check_result %d",check_result);
        if(check_result != 0)
        {
            APP_UART_LOG(" uart1 recv cmd");
            print_r(uart_speech_chip_rx_buf,check_result);
            #if RECV_LEN_BYTE
            trans_flag  = wt_app_cmd_compare(uart_speech_chip_rx_buf[4]);
            #else
            trans_flag  = wt_app_cmd_compare(uart_speech_chip_rx_buf[3]);
            #endif //RECV_LEN_BYTE
            if(!trans_flag)
            {
                APP_UART_LOG("trans_flag");
                hub_uart_send_data(WT_HSUART,uart_speech_chip_rx_buf,check_result);
                return 0;
            }
            rec_from = WT_UART1;
            #if RECV_LEN_BYTE
            buff_s = uart_speech_chip_rx_buf+3;
            check_result -= 5;
            #else
            buff_s = uart_speech_chip_rx_buf+2;
            check_result -= 4;
            #endif//RECV_LEN_BYTE
        }
    }
    return check_result;
}


u16 wt_app_deal_msg(void)
{

    u16 cbuf_data_num = u_mas_t.wdata;
    u16 check_result = 0;
    bool trans_flag = 0;
    if(cbuf_data_num)
    {
        APP_UART_LOG("wt_app_deal_msg");
        check_result = app_uart_data_analysis(&u_mas_t,uart_master_rx_buf,cbuf_data_num);
        if(check_result != 0)
        {
//            APP_UART_LOG(" hsuart recv cmd");
            print_r(uart_master_rx_buf,check_result);
            #if RECV_LEN_BYTE
            trans_flag  = wt_app_cmd_compare(uart_master_rx_buf[4]);
            #else
            trans_flag  = wt_app_cmd_compare(uart_master_rx_buf[3]);
            #endif //RECV_LEN_BYTE
            if(!trans_flag)
            {
                hub_uart_send_data(WT_UART1,uart_master_rx_buf,check_result);
                return 0;
            }
            rec_from = WT_HSUART;
            #if RECV_LEN_BYTE
            buff_m = uart_master_rx_buf+3;
            check_result = check_result-5;
            #else
            buff_m = uart_master_rx_buf+2;
            check_result = check_result-4;
            #endif//RECV_LEN_BYTE
        }
    }
    return check_result;
}
#else
u16 app_uart_data_analysis(hub_cbuf_t* cbuf_t,u8* buff,u16 len,u8 dev)
{
    APP_UART_LOG("app_uart_data_analysis");
    u16 i = 0;
    u16 data_len = 0;
    u8 crc = 0;
    u8 data[2];
    u8 check_step=PACK_HEAD;
    u8* buff_temp = buff;
//    hub_cbuf_read(cbuf_t,buff,len);
//    print_r(buff,len);
    while(1)
    {
        switch(check_step)
        {
            case PACK_HEAD:
//                APP_UART_LOG("PACK_HEAD");
                hub_cbuf_read(cbuf_t,data,1);
                if(data[0] != 0x7e)
                {
                    return 0;
                }
                buff_temp[0] = data[0];
                buff_temp++;
                len--;
                check_step = PACK_LEN;
                break;

            case PACK_LEN:
//                APP_UART_LOG("PACK_LEN");
                if(dev == WT_HSUART)
                {
                    #if RECV_LEN_BYTE
                    hub_cbuf_read(cbuf_t,data,2);
                    data_len = ((data[0]<<8)|data[1]);
                    if(len<=data_len)
                    {
                        return 0;
                    }
                    buff_temp[0] = data[0];
                    buff_temp[1] = data[1];
                    buff_temp+=2;
                    len-=2;
                    #else
                    hub_cbuf_read(cbuf_t,data,1);
                    data_len = data[0];
                    if(len<=data_len) return 0;
                    buff_temp[0] = data[0];
                    buff_temp++;
                    len--;
                    #endif
                }
                else
                {
                    hub_cbuf_read(cbuf_t,data,1);
                    data_len = data[0];
//                    APP_UART_LOG("LEN %d DATA_LEN %d",len,data_len);
                    if(len<=data_len) return 0;
                    buff_temp[0] = data[0];
                    buff_temp++;
                    len--;
                }
                check_step = PACK_DATA;
                break;
            case PACK_DATA:
//                APP_UART_LOG("PACK_DATA");
                if(dev==WT_HSUART)
                {
                    #if RECV_LEN_BYTE
                    hub_cbuf_read(cbuf_t,buff_temp,data_len-3);
                    #else
                    hub_cbuf_read(cbuf_t,buff_temp,data_len-2);
                    #endif
                }
                else
                {
                    hub_cbuf_read(cbuf_t,buff_temp,data_len-2);
                }

                check_step =  PACK_CRC;
                break;

            case PACK_CRC:
//                APP_UART_LOG("PACK_CRC");
                if(dev==WT_HSUART)
                {
                    #if RECV_LEN_BYTE
                    for(i = 0; i<data_len-3 ;i++)
                    {
                        crc += buff_temp[i];
                    }
                    crc += (((data_len>>8)&0xff)+(data_len&0xff));
                    buff_temp += (data_len-3);
                    #else
                    for(i = 0; i<data_len-2 ;i++)
                    {
                        crc += buff_temp[i];
                    }
                    crc += data_len;
                    buff_temp += (data_len-2);
                    #endif
                }
                else
                {
                    for(i = 0; i<data_len-2 ;i++)
                    {
                        crc += buff_temp[i];
                    }
                    crc += data_len;
                    buff_temp += (data_len-2);
                }

                hub_cbuf_read(cbuf_t,data,1);
                if(data[0]!= crc)
                {
                    return 0;
                }
                buff_temp[0] = crc;
                buff_temp++;
                check_step = PACK_TAIL;
                break;
            case PACK_TAIL:
//                APP_UART_LOG("PACK_TAIL");
                hub_cbuf_read(cbuf_t,data,1);
                if(data[0]!= 0xEF)
                {
                    return 0;
                }
                buff_temp[0] = data[0];
                check_step = PACK_END;
                break;
            case PACK_END:
                //APP_UART_LOG("PACK_END");
                return (data_len+2);
                break;
            default:
                break;
        }
    }
}
u16 wt_app_trans_msg(void)
{
    u16 cbuf_data_num = u_spe_t.wdata;
    u16 check_result = 0;
    bool trans_flag = 0;
    if(cbuf_data_num&&(rec_time_out>5))
    {
        APP_UART_LOG("wt_app_trans_msg");
        check_result = app_uart_data_analysis(&u_spe_t,uart_speech_chip_rx_buf,cbuf_data_num,WT_UART1);
//        APP_UART_LOG("check_result %d",check_result);
        if(check_result != 0)
        {
            APP_UART_LOG(" uart1 recv cmd");
            print_r(uart_speech_chip_rx_buf,check_result);
            rec_from = WT_UART1;
            buff_s = uart_speech_chip_rx_buf+2;
            check_result -= 4;
        }
    }
    return check_result;
}

u16 wt_app_deal_bt_msg()
{
    u16 cbuf_data_num = u_ble_t.wdata;
    u16 check_result = 0;
    bool trans_flag = 0;
    if(cbuf_data_num)
    {
        APP_UART_LOG("wt_app_bt_deal_msg");
        APP_UART_LOG("wdata = %d \n",u_ble_t.wdata);
        check_result = app_uart_data_analysis(&u_ble_t,uart_ble_chip_rx_buf,cbuf_data_num,WT_HSUART);
        if(check_result != 0)
        {
//          APP_UART_LOG(" hsuart recv cmd");
//          print_r(uart_master_rx_buf,check_result);
            #if RECV_LEN_BYTE
            trans_flag  = wt_app_cmd_compare(uart_ble_chip_rx_buf[4]);
            #else
            trans_flag  = wt_app_cmd_compare(uart_ble_chip_rx_buf[3]);
            #endif //RECV_LEN_BYTE
            if(!trans_flag)
            {
                hub_ble_send_data(uart_ble_chip_rx_buf,check_result);
                return 0;
            }
            rec_from = WT_BLE_UART;
            #if RECV_LEN_BYTE
            buff_b = uart_ble_chip_rx_buf+3;
            check_result = check_result-5;
            #else
            buff_b = uart_ble_chip_rx_buf+2;
            check_result = check_result-4;
            #endif//RECV_LEN_BYTE
        }
    }
    return check_result;

}

u16 wt_app_deal_msg(void)
{

    u16 cbuf_data_num = u_mas_t.wdata;
    u16 check_result = 0;
    bool trans_flag = 0;
    if(cbuf_data_num)
    {
        APP_UART_LOG("wt_app_deal_msg");
        check_result = app_uart_data_analysis(&u_mas_t,uart_master_rx_buf,cbuf_data_num,WT_HSUART);
        if(check_result != 0)
        {
//            APP_UART_LOG(" hsuart recv cmd");
//          print_r(uart_master_rx_buf,check_result);
            #if RECV_LEN_BYTE
            trans_flag  = wt_app_cmd_compare(uart_master_rx_buf[4]);
            #else
            trans_flag  = wt_app_cmd_compare(uart_master_rx_buf[3]);
            #endif //RECV_LEN_BYTE
            if(!trans_flag)
            {
                hub_uart_send_data(WT_UART1,uart_master_rx_buf,check_result);
                return 0;
            }
            rec_from = WT_HSUART;
            #if RECV_LEN_BYTE
            buff_m = uart_master_rx_buf+3;
            check_result = check_result-5;
            #else
            buff_m = uart_master_rx_buf+2;
            check_result = check_result-4;
            #endif//RECV_LEN_BYTE
        }
    }
    return check_result;
}
#endif // SPEECH_TWO_BYTE_LEN

u8 temp_arr[9];
AT(.text.wt.uart)
void app_send_ask(u8 expand,u8 cmd,u8 ans,u8 uart_dev)
{
    APP_UART_LOG("%s",__func__);
    APP_UART_LOG("uart_dev = %d \n",uart_dev);
    #if RECV_LEN_BYTE
    temp_arr[0] = 0x7E;
    temp_arr[1] = 0X00;
    temp_arr[2] = 0x07;
    temp_arr[3] = 0xFF;
    temp_arr[4] = expand;
    temp_arr[5] = cmd;
    temp_arr[6] = ans;
    temp_arr[7] = temp_arr[1]+temp_arr[2]+temp_arr[3]+temp_arr[4]+temp_arr[5]+temp_arr[6];
    temp_arr[8] = 0xEF;
    if(uart_dev < WT_UART_DEVMAX){
        APP_UART_LOG("hub_uart_send_data \n");
        //print_r(temp_arr,9);
        hub_uart_send_data(uart_dev,temp_arr,9);
    }else if(uart_dev == WT_BLE_UART){
        //print_r(temp_arr,9);
        hub_ble_send_data(temp_arr,9);
    }

    #else
    u8 temp_arr[8];
    temp_arr[0] = 0x7E;
    temp_arr[1] = 0x06;
    temp_arr[2] = 0xFF;
    temp_arr[3] = expand;
    temp_arr[4] = cmd;
    temp_arr[5] = ans;
    temp_arr[6] = temp_arr[1]+temp_arr[2]+temp_arr[3]+temp_arr[4]+temp_arr[5];
    temp_arr[7] = 0xEF;
    hub_uart_send_data(uart_dev,temp_arr,8);
    #endif // RECV_LEN_BYTE
}
void app_send_cmd(u8 uart_dev,u8 cmd,u8* data,u16 data_len)
{
    APP_UART_LOG("%s",__func__);
    u8 temp_arr[30];
    memset(temp_arr,0,30);
    u8 crc = 0;
    u8 len = 0;
    temp_arr[0] = 0x7E;
    #if RECV_LEN_BYTE
    *((u16*)temp_arr+1) = data_len+6;

    temp_arr[3] = 0xff;
    if(uart_dev == WT_BLE_UART)temp_arr[4] = WT_BLE;
    else temp_arr[4] = WT_DISPLAY;
    temp_arr[5] = cmd;
    for (int i = 0; i < data_len; i++)
    {
        temp_arr[i+6] = data[i];
    }
    for(int i = 0;i<data_len+5;i++)
    {
        crc += temp_arr[i+1];
    }
    temp_arr[data_len+6] = crc;
    len = data_len+7;
    #else
    temp_arr[1] = data_len+5;
    temp_arr[2] = 0XFF;
    temp_arr[3] = WT_DISPLAY;
    temp_arr[4] = cmd;
    for (int i = 0; i < data_len; i++)
    {
        temp_arr[i+5] = data[i];
    }
    for(int i = 0;i<data_len+4;i++)
    {
        crc += temp_arr[i+1];
    }
    temp_arr[data_len+5] = crc;
    len = data_len+6;
    #endif //RECV_LEN_BYTE
    temp_arr[len] = 0xEF;
    print_r(temp_arr,len+1);

    if(uart_dev == WT_HSUART){
        hub_uart_send_data(uart_dev,temp_arr,len+1);
    }else if(uart_dev == WT_BLE_UART){
        hub_ble_send_data(temp_arr,len+1);
    }
}


u32 freq = 0;
u8 pwm_duty1=0;
u8 pwm_duty2=0;
u8 pwm_duty3=0;

u8  ui_size_temp[4];
u32 ui_size = 0;

static void app_wt_display_expand(u8* buf,u16 len)
{
    u8 result = 0;
    u16 index = 0;
    switch(buf[0])
    {
        case WT_VER_INFO:
            APP_UART_LOG("WT_VER_INFO");
            APP_UART_LOG("len = %d\n",len);
            if(len!=1) result = 1;
            if(rec_from == WT_BLE_UART) result = 0;
            if(result == 0)
            {
                // if(rec_from == WT_BLE_UART) {
                    app_send_cmd(rec_from,buf[0],ver_id,sizeof(ver_id)-1);
                // }else{
                //     app_send_cmd(WT_HSUART,buf[0],ver_id,sizeof(ver_id)-1);
                // }
            }
            else
            {
                app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            }
            break;
        case WT_MUSIC_INDEX_PLAY:
            APP_UART_LOG("WT_MUSIC_INDEX_PLAY");
            index  = buf[1]<<8|buf[2];
            if(len!=3 || (index == 0)) result = 1;
            else{

                result = hub_music_index_play(index-1);
                if(result == 0x00){
                    hub_bust_on();
                }
            }
            app_send_ask(WT_BLE,buf[0],result,rec_from);
            break;
        case WT_MUSIC_SET_VOL:
            APP_UART_LOG("WT_MUSIC_SET_VOL");
            if(len!=2) result = 1;
            else
            {
                result = hub_music_set_vol(buf[1]);
            }
            app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            break;
        case WT_VIDEO_INDEX:
            APP_UART_LOG("WT_VIDEO_INDEX");
            index = (buf[1]<<8)|buf[2];
            u8 speed    = buf[3];
            u8 mode     = buf[4];
            u8 interval = buf[5];
            if(len!=6) result = 1;
            else
            {
                result = hub_ui_t.wt_display(index,speed,mode,interval);
            }
            app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            break;
        case WT_VIDEO_SPEED:
            if(buf[1]==0||buf[1]>10||len!=2)    result = 1;
            else
            {
                result = hub_ui_t.wt_ani_speed(buf[1]);
            }
            app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            break;

        case WT_VIDEO_PAUSE:
            if(buf[1]>1||len!=2)
            {
                result = 1;
            }
            else if(buf[1] == 0)
            {
                result = hub_ui_t.wt_ani_status(0);
            }
            else if(buf[1]==1)
            {
                result = hub_ui_t.wt_ani_status(1);
            }
            app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            break;
        case WT_SCREEN_CLEAR:
            if(len != 1 )result = 1;
            else
            {
                hub_ui_t.wt_ui_destroy();
            }
            app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            break;
        case WT_QR_DISPLAY:
            APP_UART_LOG("WT_QR_DISPLAY");
            u16 len_t     = buf[1]|buf[2];
            u16 qr_wide   = buf[3]|buf[4];
            if(len-5!=len_t) result = 1;
            else result=hub_ui_t.wt_qr_display(buf+5,len_t,qr_wide);
            app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            break;
        case WT_SET_PWM_DUTY:
            if(buf[1] == 0 || buf[1]>7||buf[2]>100||len!=3) result = 1;
            else
            {
                if(buf[1] == 1)
                {
                    pwm_duty1 = buf[2];
                    bsp_pwm_duty_set(GPIO_PB7,buf[2],0);
                }
                else if(buf[1] == 2)
                {
                    pwm_duty2 = buf[2];
                    bsp_pwm_duty_set(GPIO_PB6,buf[2],0);
                }
                else if(buf[1] == 3)
                {
                    pwm_duty3 = buf[2];
                    bsp_pwm_duty_set(GPIO_PB5,buf[2],0);
                }
            }
            app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            break;
        case WT_TFT_BLK:
            APP_UART_LOG("WT_TFT_BLK");
            if(buf[1]>1||len!=2)
            {
              result = 1;
            }
            #if (GUI_SELECT == GUI_TFT_JD9853) || (GUI_SELECT== GUI_TFT_320_ST77916)||(GUI_SELECT== GUI_TFT_JD9855)
            else if(buf[1] == 0)
            {
                GPIOF &= ~BIT(1);
            }
            else if(buf[1]==1)
            {
                GPIOF |= BIT(1);
            }
            #else
            else if(buf[1] == 0)
            {
                oled_set_brightness(0);
            }
            else if(buf[1]==1)
            {
                oled_set_brightness(1);
            }
            #endif

            app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            break;
        case WT_SET_PIC_POS:
            APP_UART_LOG("WT_SET_PIC_POS");
            u8* buf_temp=buf+1;
            u16 len_temp = len-1;
            result = hub_ui_t.wt_overlay(buf_temp,len_temp);
            app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            break;
        case WT_VIDEO_SINGL:
            APP_UART_LOG("WT_VIDEO_SINGL");
            index = buf[1]<<8|buf[2];
            if(len != 5) result = 1;
            else result = hub_ui_t.wt_singl_set_ui(index,buf[3],buf[4]);
            app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            break;
        case WT_GET_UI_SIZE:
            APP_UART_LOG("WT_GET_UI_SIZE");
            index = buf[1]<<8|buf[2];
            if(len!=3||index>ui_total||index == 0) memset(ui_size_temp,0,4);
            else
            {
                 ui_size = get_ui_size(index-1);
                 ui_size_temp[0] = ui_size>>24;
                 ui_size_temp[1] = ui_size>>16;
                 ui_size_temp[2] = ui_size>>8;
                 ui_size_temp[3] = ui_size;
                 APP_UART_LOG("ui_size %d",ui_size);
                 print_r(ui_size_temp,4);
            }
            app_send_cmd(WT_HSUART,buf[0],ui_size_temp,4);
            break;

        case WT_UPDATE_DATA:
            APP_UART_LOG("WT_UPDATE_DATA");
            result = hub_get_update_status();
            if(result==0)
            {
                hub_uart_set_baud(WT_HSUART,115200);
                app_send_ask(WT_DISPLAY,buf[0],1,rec_from);
                break;
            }
            result = hub_update_date_sep((buf[1]<<8)|buf[2]);
            if(result)
            {
                app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
                delay_ms(50);
                hub_uart_set_baud(WT_HSUART,115200);
                hub_update_fail();
                break;
            }
            update_time_out = 0;
            result = hub_update_process(buf+3,len-3);
            //printf("callback_result %d" , result);
            if(result == 0xff)
            {
                if(u_info.update_code_ui == 3)
                {
                    memset(wt_ui_err,1,UI_MAX);
                    os_spiflash_erase(FLASH_SECTOR1_ADDR);
                    os_spiflash_program(wt_ui_err,FLASH_SECTOR1_ADDR,UI_MAX);
                }
                app_send_ask(WT_DISPLAY,buf[0],0,rec_from);
                delay_ms(1);
                app_send_ask(WT_DISPLAY,0X23,0,rec_from);
                delay_ms(1);
                hub_update_code_finish_done();
            }
            if(result == 0xfe)
            {
                if(u_info.update_code_ui == 2)
                {
                    APP_UART_LOG("-----UI 2");
                    wt_ui_update_err(cur_up_ui_index,1);
                }
                if(u_info.update_code_ui == 4)
                {
                     APP_UART_LOG("-----UI 4");
                    set_wt_ui_err(1);
                    os_spiflash_read(&ui_total,UI_TOTAL,2);
                    os_spiflash_read(&ui_ani,UI_ANI,2);
                    os_spiflash_read(&ui_pic,UI_PIC,2);
                    APP_UART_LOG("TOTAL %d ANI %d PIC %d",ui_total,ui_ani,ui_pic);
                }
                app_send_ask(WT_DISPLAY,buf[0],0,rec_from);
                delay_ms(1);
                app_send_ask(WT_DISPLAY,0X23,0,rec_from);
                delay_ms(1);
            }
            else
            {
                app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            }
            break;
        case WT_UPDATE_INFO:
            APP_UART_LOG("WT_UPDATE_SIZE");
            result = hub_update_ui_code_info(buf+1,6);
            if(!result)
            {
                update_time_out = 0;
                hub_ui_t.wt_ui_destroy();
                hub_music_status_control(M_STOP);
                if(buf[1]==2)
                {
                    cur_up_ui_index = (buf[2]<<8|buf[3])-1;
                    wt_ui_update_err(cur_up_ui_index,0);
                }
                if(buf[1]==3||buf[1]==4)
                {
                    memset(wt_ui_err,0,UI_MAX);
                    os_spiflash_erase(FLASH_SECTOR1_ADDR);
                    os_spiflash_program(wt_ui_err,FLASH_SECTOR1_ADDR,UI_MAX);
                }
            }
            //如果是蓝牙，下一包要等BUF满250字节
            app_send_ask(WT_DISPLAY,WT_UPDATE_INFO,result,rec_from);
            break;

        case WT_SET_BAUD:
            if(len!= 5) result = 1;
            app_send_ask(WT_DISPLAY,buf[0],result,rec_from);
            delay_ms(50);
            hub_uart_set_baud(buf[1],(buf[2]<<16|buf[3]<<8|buf[4]));


            break;

        default:
            break;
    }
}
#if SPEECH_TWO_BYTE_LEN
void deal_speed_chip_uart_msg(u16 len,u8 dev)
{
    APP_UART_LOG("deal_speed_chip_uart_msg");
    if(dev == WT_HSUART)
    {
        hub_uart_send_data(WT_UART1,uart_master_rx_buf,len+5);
    }
    else if(dev == WT_UART1)
    {
        hub_uart_send_data(WT_HSUART,uart_speech_chip_rx_buf,len+5);
    }
}

#else
void single_blen_to_double_blen(u8*buff,u16 buff_len,u8 dev)
{
    u8 temp_arr[30];
    memset(temp_arr,0,30);
    temp_arr[0] = 0x7E;
    temp_arr[1] = 00;
    temp_arr[2] = (buff[1]+1);
    memcpy(temp_arr+3,buff+2,buff_len-2);
    temp_arr[buff_len-1]+=1;
    hub_uart_send_data(dev,temp_arr,buff_len+1);
    print_r(temp_arr,buff_len+1);
}
void double_blen_to_single_blen(u8* buff,u16 buff_len,u8 dev)
{
    u8 temp_arr[30];
    u8* temp_ptr = temp_arr;
    memset(temp_arr,0,30);
    temp_arr[0] = 0x7E;
    temp_arr[1] = (buff[2]-1);
    memcpy(temp_arr+2,buff+3,buff_len-3);
    temp_arr[buff_len-3]-=1;
    hub_uart_send_data(dev,temp_arr,buff_len-1);
    print_r(temp_arr,buff_len-1);
}
void deal_speed_chip_uart_msg(u16 len,u8 dev)
{
    if(dev == WT_HSUART)
    {
        double_blen_to_single_blen(uart_master_rx_buf,len+5,WT_UART1);
    }
    else if(dev == WT_UART1)
    {
        single_blen_to_double_blen(uart_speech_chip_rx_buf,len+4,WT_HSUART);
    }
}
#endif // SPEECH_TWO_BYTE_LEN
static void wt_uart_process(u8* buff,u16 len)
{
    switch(buff[1])
    {
        case WT_DISPLAY:
            app_wt_display_expand(buff+2,len-2);
            break;
        case WT_SPEEDCH:
            APP_UART_LOG("WT_SPEEDCH");
            deal_speed_chip_uart_msg(len,rec_from);
            break;
        case WT_BLE:
            Process_protocol_cmd(uart_trans_backpack_buf, buff-3, Send_WT_protocol_buf,rec_from);
            break;
        default:
            break;
    }
}


static void wt_ble_to_uart_process(hub_cbuf_t *cbuf_t)
{
    unsigned short uart_data_length = 0;
    unsigned char data[550];
    data[uart_data_length++] = 0x05;
    data[uart_data_length++] = 0x03;


    if(cbuf_t->wdata >= 512) uart_data_length += 512;
    else  uart_data_length += cbuf_t->wdata;
    hub_cbuf_read(cbuf_t,&data[2],(uart_data_length-2));

    extern unsigned char Send_WT_protocol_buf(unsigned char tx_buf[], unsigned char data[], unsigned short data_length);
    Send_WT_protocol_buf(uart_trans_ble_to_tx_buf,data,uart_data_length);

}

void deal_update_time_out(void)
{
    u8 status = hub_get_update_status();
//    APP_UART_LOG("status %d update_time_out %d",status,update_time_out);
    if(status&&(update_time_out >= UPDATE_TIME_OUT))
    {
        APP_UART_LOG("UPDATE OUT");
        app_send_ask(WT_DISPLAY,0X23,1,WT_HSUART);
        app_send_ask(WT_DISPLAY,0X23,1,WT_UART1);
        hub_uart_set_baud(WT_HSUART,115200);
        hub_update_fail();

    }
}
void wt_app_uart_scan(void)
{
    wt_key_scan();


  static u8 pwrkey_press_time = 0;
    static bool pwrkey_was_pressed = false;
    
    if (IS_PWRKEY_PRESS()) {

        printf("pwrkey press\n");
        if (!pwrkey_was_pressed) {
            pwrkey_was_pressed = true;
         
        }

    } else {
        if (pwrkey_was_pressed) {

            printf("pwrkey key_change_pic\n");
            //key_flag = 1;
            GPIOF |= BIT(1);

            func_cb.frm_main = func_wt_form_create();  // 把窗体交给系统显示
            os_gui_draw();  // 强制刷新屏幕
            //key_change_pic();  // 切换图
            pwrkey_was_pressed = false;

        }
    }


    hub_music_end_play();
    hub_ui_t.wt_singl_display();
    deal_update_time_out();
    hub_ui_t.push_mode.push_func();
    u16 ret = wt_app_deal_msg();
    if(ret)
    {
        wt_uart_process(buff_m,ret);
    }
    u16 ret1 = wt_app_trans_msg();
    if(ret1)
    {
        wt_uart_process(buff_s,ret1);
    }
    if(u_trans_rx.wdata)
    {
        wt_ble_to_uart_process(&u_trans_rx);
    }
    /***************************************************************/
    u16 ret2 = 0;
    if((hub_get_update_status()) && (u_ble_t.wdata == 522))
    {
        //printf("sys_clk = %d \n", sys_clk_get());
        ret2 = wt_app_deal_bt_msg();
    }else if((hub_get_update_status()) != 0x01){
        ret2 = wt_app_deal_bt_msg();
    }
    if(ret2)
    {
        //printf("rec_from = %d \n", rec_from);
        wt_uart_process(buff_b,ret2);
    }
    /*****************************************************************/
}
