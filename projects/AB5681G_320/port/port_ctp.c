#include "include.h"
#include "port_ctp.h"

#if CHIP_PACKAGE_QFN40
void port_ctp_init(void)
{
    GPIOBDIR &= ~BIT(7);                            //RST
    GPIOBSET = BIT(7);
    GPIOBDE |= BIT(7);
    GPIOBFEN &= ~BIT(7);

    GPIOBDIR |= BIT(6) | BIT(5);                    //SCL SDA
    GPIOBPU |= BIT(6) | BIT(5);
    GPIOBDE |= BIT(6) | BIT(5);
    GPIOBFEN |= BIT(6) | BIT(5);
    FUNCMCON2 = (4 << 12);
}

void port_ctp_exit(void)
{
    GPIOBPU &= ~(BIT(6) | BIT(5));                  //SCL SDA
    GPIOBDE &= ~(BIT(6) | BIT(5));                  //analog io status

    GPIOBDE &= ~(BIT(7));                           //RST
    GPIOBDIR |= BIT(7);                             //analog io status
}
#else
//QFN32
void port_ctp_init(void)
{
#if (CHIP_PACKAGE_SELECT == CHIP_5682C)
    GPIOEDIR &= ~BIT(3);                            //RST  PE3
    GPIOESET = BIT(3);
    GPIOEDE |= BIT(3);
    GPIOEFEN &= ~BIT(3);

    GPIOFDIR |= BIT(1) | BIT(2);                    //SCL SDA  PF1 和PF2
    GPIOFPU |= BIT(1) | BIT(2);
    GPIOFDE |= BIT(1) | BIT(2);
    GPIOFFEN |= BIT(1) | BIT(2);
    FUNCMCON2 = (5 << 12);                          // IIC1 G5
#elif (CHIP_PACKAGE_SELECT == CHIP_5682A_B)
    GPIOEDIR &= ~BIT(7);                            //RST  PE7
    GPIOESET = BIT(7);
    GPIOEDE |= BIT(7);
    GPIOEFEN &= ~BIT(7);

    GPIOEDIR |= BIT(4) | BIT(5);                    //SCL SDA  PE4 和 PE5
    GPIOEPU |= BIT(4) | BIT(5);
    GPIOEDE |= BIT(4) | BIT(5);
    GPIOEFEN |= BIT(4) | BIT(5);
    FUNCMCON2 = (4 << 8);                          // IIC0 G4
#endif
}

void port_ctp_exit(void)
{
#if (CHIP_PACKAGE_SELECT == CHIP_5682C)
    GPIOFPU &= ~(BIT(1) | BIT(2));
    GPIOFDE &= ~(BIT(1) | BIT(2));

    GPIOEDE &= ~(BIT(3));
    GPIOEDIR |= BIT(3);
#elif (CHIP_PACKAGE_SELECT == CHIP_5682A_B)
    GPIOEPU &= ~(BIT(4) | BIT(5));
    GPIOEDE &= ~(BIT(7) | BIT(4) | BIT(5));
    GPIOEDIR |= BIT(7);
#endif
}
#endif //CHIP_PACKAGE_QFN40
