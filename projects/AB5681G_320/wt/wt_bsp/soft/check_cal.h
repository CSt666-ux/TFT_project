#ifndef __CHECK_CAL_H__
#define __CHECK_CAL_H__
#include "wt_project_cfg.h"

#ifdef __cplusplus
extern "C" {
#endif
/********************************************************************************************************************/
#if (TCFG_SOFT_CHECK_CAL_PROTOCOL == 1)
/********************************************************************************************************************/

extern unsigned char  calculateChecksum( unsigned char* data, unsigned short length);

extern unsigned short chip_crc16(const unsigned char *ptr, unsigned int len);

/********************************************************************************************************************/
#endif
/********************************************************************************************************************/
#ifdef __cplusplus
}
#endif

#endif

