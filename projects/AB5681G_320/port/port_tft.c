#include "include.h"
#include "port_ctp.h"

void port_tft_init(void)
{
    GPIOAFEN &= ~BIT(5);                        // CS
    GPIOADE  |=  BIT(5);
    GPIOASET  =  BIT(5);
    GPIOADIR &= ~BIT(5);

    GPIOAFEN |=  BIT(4);                        // CLK
    GPIOADE  |=  BIT(4);
    GPIOACLR  =  BIT(4);
    GPIOADIR &= ~BIT(4);

#if (GUI_MODE_SELECT == MODE_4WIRE_8BIT || GUI_MODE_SELECT == MODE_3WIRE_9BIT_2LINE)
    GPIOAFEN |= BIT(2);                         // D0
    GPIOADE  |= BIT(2);
    GPIOADIR |= BIT(2);
    DC_ENABLE();

#else
    GPIOAFEN |= (BIT(2)|BIT(3)|BIT(1)|BIT(0));  // D0/D1/D2/D3
    GPIOADE  |= (BIT(2)|BIT(3)|BIT(1)|BIT(0));
    GPIOADIR |= (BIT(2)|BIT(3)|BIT(1)|BIT(0));
#endif

#if (GUI_SELECT == GUI_TFT_RM67162)
    // D1_PowerEN (PA3) 配成普通IO输出
    GPIOAFEN &= ~BIT(3);
    GPIOADE  |= BIT(3);
    GPIOASET  = BIT(3);
    GPIOADIR &= ~BIT(3);
    // D2_PowerSW (PA1) 配成普通IO输出
    GPIOAFEN &= ~BIT(1);
    GPIOADE  |= BIT(1);
    GPIOASET  = BIT(1);
    GPIOADIR &= ~BIT(1);
    // res (PB1) 配成普通IO输出
    GPIOBFEN &= ~BIT(1);                            //RESET
    GPIOBDE  |= BIT(1);
    GPIOBSET = BIT(1);
    GPIOBDIR &= ~BIT(1);
    GPIOBCLR = BIT(1);
#endif

    FUNCMCON2 = BIT(28);
}

void port_tft_reset(void)
{
//    GPIOAFEN &= ~BIT(7);                            //RESET
//    GPIOADE  |= BIT(7);
//    GPIOASET = BIT(7);
//    GPIOADIR &= ~BIT(7);
//    GPIOACLR = BIT(7);
//    delay_ms(10);
//    GPIOASET = BIT(7);
//    delay_ms(10);


    // GPIOBFEN &= ~BIT(1);                            //RESET
    // GPIOBDE  |= BIT(1);
    // GPIOBSET = BIT(1);
    // GPIOBDIR &= ~BIT(1);
    // GPIOBCLR = BIT(1);
    // delay_ms(10);
    // GPIOBSET = BIT(1);
    // delay_ms(10);
}

void port_tft_exit(void)
{
    GPIOADE  &= ~(BIT(2)|BIT(3)|BIT(1)|BIT(0)|BIT(4)|BIT(5)|BIT(7));
    GPIOADIR |= (BIT(2)|BIT(3)|BIT(1)|BIT(0)|BIT(4)|BIT(5)|BIT(7));
}
