#include "check_cal.h"

#ifdef __cplusplus
extern "C" {
#endif
/********************************************************************************************************************/
#if (TCFG_SOFT_CHECK_CAL_PROTOCOL == 1)
/********************************************************************************************************************/

unsigned char  calculateChecksum( unsigned char* data, unsigned short length)
{
    unsigned char sum = 0;
    for (unsigned short i = 0; i < length; ++i) {
        sum += data[i];
    }
    return sum;
}

unsigned short chip_crc16(const unsigned char *ptr, unsigned int len)
{
	unsigned short crc_ta[16] =
	{
		0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50a5, 0x60c6, 0x70e7,
		0x8108, 0x9129, 0xa14a, 0xb16b, 0xc18c, 0xd1ad, 0xe1ce, 0xf1ef,
	};
	unsigned short crc;
	unsigned char da;
	crc = 0;
	while (len-- != 0)
	{
		da = crc >> 12;
		crc <<= 4;
		crc ^= crc_ta[da ^ (*ptr / 16)];
		da = crc >> 12;
		crc <<= 4;
		crc ^= crc_ta[da ^ (*ptr & 0x0f)];
		ptr++;
	}
	return (crc);
}

/********************************************************************************************************************/
#endif
/********************************************************************************************************************/
#ifdef __cplusplus
}
#endif 

