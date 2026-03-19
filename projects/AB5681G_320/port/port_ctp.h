#ifndef _PORT_CTP_H
#define _PORT_CTP_H

#if CHIP_PACKAGE_QFN40
#define PORT_CTP_INT            IO_PB4
#define PORT_CTP_INT_VECTOR     PORT_INT5_VECTOR

#define PORT_CTP_RST_H()        GPIOBSET = BIT(7);
#define PORT_CTP_RST_L()        GPIOBCLR = BIT(7);

#else
#if (CHIP_PACKAGE_SELECT == CHIP_5682C)
    #define PORT_CTP_INT            IO_PF3
    #define PORT_CTP_INT_VECTOR     PORT_INT6_VECTOR

    #define PORT_CTP_RST_H()        GPIOFSET = BIT(3);
    #define PORT_CTP_RST_L()        GPIOFCLR = BIT(3);
#elif (CHIP_PACKAGE_SELECT == CHIP_5682A_B)
    #define PORT_CTP_INT            IO_PE6
    #define PORT_CTP_INT_VECTOR     PORT_INT6_VECTOR

    #define PORT_CTP_RST_H()        GPIOESET = BIT(6);
    #define PORT_CTP_RST_L()        GPIOECLR = BIT(6);
#endif
#endif // CHIP_PACKAGE_QFN40

void port_ctp_init(void);
void port_ctp_exit(void);

#endif
