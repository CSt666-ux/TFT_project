#ifndef _PORT_TFT_H
#define _PORT_TFT_H

//INT
#define PORT_TFT_INT            IO_PA6
#define PORT_TFT_INT_VECTOR     PORT_INT1_VECTOR

//RST
#define PORT_TFT_RST            IO_PB1
#define PORT_TFT_RST_H()        GPIOBSET = BIT(1);
#define PORT_TFT_RST_L()        GPIOBCLR = BIT(1);

//CS
#define TFT_SPI_CS_EN()         GPIOACLR = BIT(5);
#define TFT_SPI_CS_DIS()        GPIOASET = BIT(5);

//BL
#if CHIP_PACKAGE_QFN40
#define PORT_TFT_BL             GPIO_PF1  //pwm_gpio
#define LCD_BL_EN()             {GPIOFDIR &= ~BIT(1); GPIOFDE  |= BIT(1); GPIOFSET  = BIT(1);}
#define LCD_BL_DIS()            {GPIOFDIR |= BIT(1); GPIOFDE  &= ~BIT(1);}
#else
#define PORT_TFT_BL             GPIO_PB4
#define LCD_BL_EN()             {GPIOBDIR &= ~BIT(4); GPIOBDE  |= BIT(4); GPIOBSET  = BIT(4);}
#define LCD_BL_DIS()            {GPIOBDIR |= BIT(4); GPIOBDE  &= ~BIT(4);}
#endif // CHIP_PACKAGE_QFN40

//RS
#define TFT_SPI_DATA_EN()       GPIOASET = BIT(7);
#define TFT_SPI_CMD_EN()        GPIOACLR = BIT(7);

#if (GUI_SELECT == GUI_TFT_RM67162)
//EN --D1 (PA3)
#define TFT_EN_H()       {GPIOA |= BIT(3);}
#define TFT_EN_L()       {GPIOA &= ~BIT(3);}

//SW --D2 (PA1)
#define TFT_SW_H()       {GPIOA |= BIT(1);}
#define TFT_SW_L()       {GPIOA &= ~BIT(1);}

#endif


#if (GUI_MODE_SELECT == MODE_4WIRE_8BIT)
#define   DC_ENABLE()           {GPIOAFEN &= ~BIT(7); GPIOADE |=  BIT(7);GPIOASET = BIT(7); GPIOADIR &= ~BIT(7);} // DC脚 设置输出
#define   DC_CMD_EN()           TFT_SPI_CMD_EN();           // DC 拉低
#define   DC_DATA_EN()          TFT_SPI_DATA_EN();          // DC 拉高
#elif (GUI_MODE_SELECT == MODE_3WIRE_9BIT || GUI_MODE_SELECT == MODE_3WIRE_9BIT_2LINE)
#define   DC_ENABLE()           {GPIOAFEN |= BIT(3); GPIOADE |=  BIT(3); GPIOADIR |= BIT(3);} //DC脚 设置输入
#define   DC_CMD_EN()           {DESPICON &= ~BIT(19);}     // DC 拉低
#define   DC_DATA_EN()          {DESPICON |= BIT(19);}      // DC 拉高
#endif

void port_tft_init(void);
void port_tft_exit(void);
void port_tft_reset(void);

#endif
