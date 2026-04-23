#include "include.h"
// 240 * 536

//#define Delay(ms) bsp_spide_cs(1);delay_ms(ms)

#if (GUI_SELECT == GUI_TFT_RM67162)


#define WriteData(v) tft_write_data(v)
#define CommEnd()    tft_write_end()

void tft_write_cmd(u8 cmd);
void tft_write_data(u8 data);
void tft_write_end(void);

AT(.com_text.tft_spi)
void tft_write_end(void)
{
    TFT_SPI_CS_DIS();
}

AT(.com_text.tft_spi)
void tft_write_cmd(u8 cmd)
{
    // BIT 3:2   0: 3wire mode 1 wire in 1 wrie out  1: 2wire mode 1wire in/out  2: 2bit bidirectional 3:4 bit bidirecional
#if (GUI_MODE_SELECT != MODE_4WIRE_8BIT)
    DESPICON &= ~(3<<2);
    DESPICON |= BIT(18);                        //1BIT 3wire control singnal
    DESPICON &= ~BIT(26);
    DESPICON &= ~BIT(19);                       // DC为 0
#elif (GUI_MODE_SELECT == MODE_4WIRE_8BIT)
    DC_CMD_EN();
    DESPICON &= ~(3<<2);
#endif
    TFT_SPI_CS_EN();
    tft_spi_sendbyte(cmd);
    TFT_SPI_CS_DIS();
    // delay_us(3); //9853需要延时
    //printf("DESPICON: %x cmd: %x \n", DESPICON, cmd);
}

AT(.com_text.tft_spi)
void tft_write_data(u8 data)
{
    
#if (GUI_MODE_SELECT != MODE_4WIRE_8BIT)
    DESPICON |= BIT(19);
#elif (GUI_MODE_SELECT == MODE_4WIRE_8BIT)
    DC_DATA_EN();
#endif

    TFT_SPI_CS_EN();
    tft_spi_sendbyte(data);
    TFT_SPI_CS_DIS();
}

//0x03: 1CMD 1ADDR 1DATA
AT(.com_text.tft_spi)
void tft_read_cmd(u8 cmd)
{
    tft_write_cmd(cmd);
}


AT(.com_text.tft_spi)
void tft_set_window(u16 x0, u16 y0, u16 x1, u16 y1)
{
    x0 += GUI_SCREEN_OFS_X;
    x1 += GUI_SCREEN_OFS_X;
    y0 += GUI_SCREEN_OFS_Y;
    y1 += GUI_SCREEN_OFS_Y;

    tft_write_cmd(0x2A);        //TFT_CASET
    tft_write_data(x0 >> 8);
    tft_write_data(x0 & 0XFF);
    tft_write_data(x1 >> 8);
    tft_write_data(x1 & 0XFF);

    tft_write_cmd(0x2B);        //TFT_PASET
    tft_write_data(y0 >> 8);
    tft_write_data(y0 & 0XFF);
    tft_write_data(y1 >> 8);
    tft_write_data(y1 & 0XFF);

    tft_write_cmd(0x3C);

    // tft_write_end();
}

AT(.com_text.tft_spi)
void tft_write_data_start(void)
{
    tft_write_cmd(0x2C);
#if (GUI_MODE_SELECT != MODE_4WIRE_8BIT)
    DESPICON |= (2<<2);
    //DESPICON &= ~(3<<2);
    DESPICON |= BIT(18);
    DESPICON |= BIT(26);
    DESPICON |= BIT(19);
#elif (GUI_MODE_SELECT == MODE_4WIRE_8BIT)
    DC_DATA_EN();
    DESPICON &= ~(3<<2);
#endif
}


#define WriteComm(v) tft_write_cmd(v)
#define ReadComm(v)  ReadComm03(v)

uint32_t tft_read_id(void)
{
    uint32_t id = 0;
    tft_read_cmd(0x04);
    id = tft_spi_getbyte();
    id = (id << 8) + tft_spi_getbyte();
    id = (id << 8) + tft_spi_getbyte();
    id = (id << 8) + tft_spi_getbyte();
    tft_write_end();
    return id;
}
void TFT_POWER_SW_CTR(u8 pwm){

    printf("TFT_POWER_SW_CTR\n");
    TFT_SW_H();
    delay_us(350);//start
    delay_ms(10);
    for(u8 i = 0 ; i < pwm; i++)
    {

        TFT_SW_L();
        delay_us(15);
        TFT_SW_H();
        delay_us(15);
            
    }
    delay_us(50);//store
    //	LCD_BLK_Clr();
    delay_us(55);//off
    TFT_SW_H();
}

void RM67162_display_point(uint16_t x1, uint16_t y1, uint16_t color)
{
//    TFT_SPI_DATA_EN();
   // delay_5ms(200);
    printf("RM67162_display_point_test_nomal\n");
    tft_set_window(0, 0, x1-1, y1-1);
    // tft_frame_start();

    TFT_SPI_DATA_EN();
    TFT_SPI_CS_EN();

    for(uint32_t i = 0; i < x1*y1; i++)
    {

            WriteData(color >> 8);
            WriteData(color);
    }
    // for (int x = 0;x <= x1; x++){
    //     for (int y = 0; y <= y1; y++){
    //         //WDT_CLR();

    //     }
    // }
    TFT_SPI_CS_DIS();

}
// void OLED_Fill(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
// {
//     uint8_t dataH = color >> 8;
//     uint8_t dataL = color & 0xFF;

//     OLED_SetWindow(x1, y1, x2, y2);
//     OLED_DC_HIGH();
//     OLED_CS_LOW();

//     for(uint32_t i = 0; i < (x2 - x1 + 1) * (y2 - y1 + 1); i++)
//     {
//         Spi1_Send_Recv_Byte(dataH);
//         Spi1_Send_Recv_Byte(dataL);
//     }

//     OLED_CS_HIGH();
// }

void tft_536_RM67162_init(void)
{
    // printf("tft_536_RM67162_init\n");
    // printf("Init: D1(PA3)=%d, D2(PA1)=%d, GPIOADIR=0x%02X\n", (GPIOA & BIT(3)) ? 1 : 0, (GPIOA & BIT(1)) ? 1 : 0, GPIOADIR);

    PORT_TFT_RST_L();
    delay_ms(100);
    PORT_TFT_RST_H();
    delay_ms(100);
    TFT_SW_L(); //SW拉低
    // printf("TFT_SW_L: D2(PA1)=%d\n", (GPIOA & BIT(1)) ? 1 : 0);

    TFT_EN_L(); //EN拉低
    // printf("TFT_EN_L: D1(PA3)=%d\n", (GPIOA & BIT(3)) ? 1 : 0);
    delay_ms(100);
    TFT_EN_H();  //EN拉高
    // printf("TFT_EN_H: D1(PA3)=%d, GPIOASET=0x%02X\n", (GPIOA & BIT(3)) ? 1 : 0, GPIOASET);
    
    delay_ms(100); 

    TFT_POWER_SW_CTR(15); 

	tft_write_cmd(0xFE);
	tft_write_data(0x04);
	tft_write_cmd(0x00);
	tft_write_data(0xDC);
	tft_write_cmd(0x01);
	tft_write_data(0x00);
	tft_write_cmd(0x02);
	tft_write_data(0x02);
	tft_write_cmd(0x03);
	tft_write_data(0x00);
	tft_write_cmd(0x04);
	tft_write_data(0x00);
	tft_write_cmd(0x05);
	tft_write_data(0x03);
	tft_write_cmd(0x06);
	tft_write_data(0x16);
	tft_write_cmd(0x07);
	tft_write_cmd(0X6A); 
	tft_write_data(0x00);
	tft_write_cmd(0xFE);  
	tft_write_data(0x0A);
	tft_write_cmd(0x29);  
	tft_write_data(0x10);	
	tft_write_cmd(0xFE); 
	tft_write_data(0x05);
	tft_write_cmd(0x05);   
	tft_write_data(0x00);
	tft_write_cmd(0xFE); 
	tft_write_data(0x07);
	tft_write_cmd(0x07);  
	tft_write_data(0x4F);
	tft_write_cmd(0xFE); 
	tft_write_data(0x01);
	tft_write_cmd(0x2A);  
	tft_write_data(0x02);
	tft_write_cmd(0x2B); 
	tft_write_data(0x73);
	tft_write_cmd(0xFE);
	tft_write_data(0x00);
	tft_write_cmd(0x51);     
	tft_write_data(0xD0);
	tft_write_cmd(0x53);     
	tft_write_data(0x20); 
	tft_write_cmd(0x35); //TE ON    
	tft_write_data(0x00);	
	tft_write_cmd(0x3A);   
	tft_write_data(0x75);	//RGB565
	tft_write_cmd(0xC4);  
	tft_write_data(0x80);

	tft_write_cmd(0x11); 	//sleep out	
	delay_ms(100);	
	tft_write_cmd(0x29); 	//display on	


}

void oled_set_brightness(u8 brightness)
{
    // RM67162 亮度控制
}

#endif
