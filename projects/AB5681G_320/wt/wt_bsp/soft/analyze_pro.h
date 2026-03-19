#ifndef __ANALYZE_PROTOCOL_H__
#define __ANALYZE_PROTOCOL_H__

#include "wt_project_cfg.h"


#ifdef __cplusplus
extern "C" {
#endif
/********************************************************************************************************************/
#if (TCFG_SOFT_ANALYZE_PROTOCOL == 1)
/********************************************************************************************************************/

//#include "cbuf.h"

#define USE_TIANKE_UART_PROTOCOL   0

#define USE_WT_UART_PROTOCOL       1

#define USE_ATCOM_UART_PROTOCOL    0

//extern unsigned char Analyze_WT_protocol_buf(cbuffer_t *protocol_cbuf,unsigned char data[]);

extern unsigned char Send_WT_protocol_buf(unsigned char tx_buf[], unsigned char data[], unsigned short data_length);


/********************************************************************************************************************/
#endif
/********************************************************************************************************************/
#ifdef __cplusplus
}
#endif

#endif


