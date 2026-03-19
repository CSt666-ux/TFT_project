#include "analyze_pro.h"
#include "wt_hub_cbuf.h"
#include "check_cal.h"
#include "bsp_sble.h"

#ifdef __cplusplus
extern "C" {
#endif
/********************************************************************************************************************/
#if (TCFG_SOFT_ANALYZE_PROTOCOL == 1)
/********************************************************************************************************************/

#if (USE_WT_UART_PROTOCOL == 1)


unsigned char Analyze_WT_protocol_buf(hub_cbuf_t *protocol_cbuf,unsigned char data[])
{
    #define WT_PROTOCOL_HEAD_FLAG  0x7E
    #define WT_PROTOCOL_END_FLAG   0xEF
    unsigned short cmd_data_length     = 0;
    unsigned char  frame_data_length   = 0;
    unsigned char  cmd_sum_value       = 0;
    /*************************************/
    unsigned char  ret                  = 0;
    while(cbuf_get_data_size(protocol_cbuf) >= 1)
    {
        cbuf_read(protocol_cbuf, &data[frame_data_length++], 1);
        if(data[0] == WT_PROTOCOL_HEAD_FLAG)
        {
            printf("head flag = 7E \n");
            cbuf_read(protocol_cbuf, &data[frame_data_length++], 1);
            cbuf_read(protocol_cbuf, &data[frame_data_length++], 1);
            cmd_data_length = (data[frame_data_length-2] << 8) | data[frame_data_length-1];
            printf("length = %d \n", cmd_data_length);
            cbuf_read(protocol_cbuf, &data[frame_data_length], (cmd_data_length-3));
            frame_data_length = frame_data_length + (cmd_data_length-3);
            //******************************检验和 计算 **********************************/
            unsigned char cal_sum_value = calculateChecksum(&data[1] , (frame_data_length-1));
            printf("cal_sum_value = %X \n", cal_sum_value);
            //***************************************************************************/
            cbuf_read(protocol_cbuf, &data[frame_data_length++], 1);
            cmd_sum_value = data[frame_data_length-1];
            printf("cmd_sum_value = %X \n", cmd_sum_value);
            /*--------------------- */
            if(cal_sum_value == cmd_sum_value){
                printf("SUM OK \n");
                cbuf_read(protocol_cbuf, &data[frame_data_length++], 1);
                printf_buf(data,frame_data_length);
                ret = 1;
                break;
            }else{
                printf("CRC ERR \n");
                frame_data_length = 0;
                continue;
            }
        }else{
            printf("head flag error = %X \n", data[0]);
            frame_data_length = 0;
            continue;
        }
    }
    return ret;
}


unsigned char Send_WT_protocol_buf(unsigned char tx_buf[], unsigned char data[], unsigned short data_length)
{
    #define WT_PROTOCOL_HEAD_FLAG  0x7E
    #define WT_PROTOCOL_END_FLAG   0xEF
    unsigned char  cmd_sum_value   = 0;
    unsigned short cmd_data_length = 0;
    unsigned char  frame_data_length   = 0;
    tx_buf[frame_data_length++] = WT_PROTOCOL_HEAD_FLAG;
    tx_buf[frame_data_length++] = 0x00;
    tx_buf[frame_data_length++] = 0x00;
    tx_buf[frame_data_length++] = 0xFF;
    tx_buf[1] = (data_length+4) >> 8;
    tx_buf[2] = (data_length+4) & 0xFF;
    memcpy(&tx_buf[frame_data_length], data, data_length);
    frame_data_length = frame_data_length + data_length;
    cmd_sum_value = calculateChecksum(&tx_buf[1] , (frame_data_length-1));
    tx_buf[frame_data_length++] = cmd_sum_value;
    tx_buf[frame_data_length++] = WT_PROTOCOL_END_FLAG;
    //printf_buf(tx_buf,frame_data_length);
    tx_buf[1] = (frame_data_length-2) >> 8;
    tx_buf[2] = (frame_data_length-2) & 0xFF;
    bsp_uart_send_data(1, tx_buf, frame_data_length);
    return 0;
}

#endif //USE_WT_UART_PROTOCOL



/********************************************************************************************************************/
#endif
/********************************************************************************************************************/
#ifdef __cplusplus
}
#endif
