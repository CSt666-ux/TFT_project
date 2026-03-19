#include "include.h"

//240*296
#if (GUI_SELECT == GUI_TFT_240_ST7789V)


#define WriteData(v) tft_write_data(v)
#define CommEnd()    tft_write_end()

void tft_write_cmd(u8 cmd);
void tft_write_data(u8 data);
void tft_write_end();

AT(.com_text.tft_spi)
void tft_write_end()
{
    TFT_SPI_CS_DIS();
}

AT(.com_text.tft_spi)
void tft_write_cmd(u8 cmd)
{
    TFT_SPI_CS_DIS();
    delay_us(1);
    TFT_SPI_CS_EN();

    // BIT 3:2   0: 3wire mode 1 wire in 1 wrie out  1: 2wire mode 1wire in/out  2: 2bit bidirectional 3:4 bit bidirecional
#if (GUI_MODE_SELECT == MODE_3WIRE_9BIT)
    DESPICON &= ~(3<<2);
    DESPICON |= BIT(18);                        //1BIT 3wire control singnal
    DESPICON &= ~BIT(26);
    DESPICON &= ~BIT(19);                       // DC为 0
#elif (GUI_MODE_SELECT == MODE_4WIRE_8BIT)
    DC_CMD_EN();
    DESPICON &= ~(3<<2);
#endif
    tft_spi_sendbyte(cmd);
}

AT(.com_text.tft_spi)
void tft_write_data(u8 data)
{
    TFT_SPI_CS_EN();
#if (GUI_MODE_SELECT == MODE_3WIRE_9BIT)
    DESPICON |= BIT(19);
#elif (GUI_MODE_SELECT == MODE_4WIRE_8BIT)
    DC_DATA_EN();
#endif
    tft_spi_sendbyte(data);

    TFT_SPI_CS_DIS();
}

//0x03: 1CMD 1ADDR 1DATA
AT(.com_text.tft_spi)
void tft_read_cmd(u8 cmd)
{
    TFT_SPI_CS_DIS();
    delay_us(1);
    TFT_SPI_CS_EN();
#if (GUI_MODE_SELECT == MODE_3WIRE_9BIT)
    DESPICON &= ~BIT(3);                        //1BIT
#elif (GUI_MODE_SELECT == MODE_4WIRE_8BIT)
    DESPICON &= ~BIT(3);                        //1BIT
#endif
    tft_spi_sendbyte(0x03);
    tft_spi_sendbyte(0x00);
    tft_spi_sendbyte(cmd);
    tft_spi_sendbyte(0x00);
}

AT(.com_text.tft_spi)
void tft_set_window(u16 x0, u16 y0, u16 x1, u16 y1)
{
    x0 += GUI_SCREEN_OFS_X;
    x1 += GUI_SCREEN_OFS_X;
    y0 += GUI_SCREEN_OFS_Y;
    y1 += GUI_SCREEN_OFS_Y;

    tft_write_cmd(0x2A);        //TFT_CASET
    tft_write_data(BYTE1(x0));
    tft_write_data(BYTE0(x0)&0XFF);
    tft_write_data(BYTE1(x1));
    tft_write_data(BYTE0(x1)&0XFF);

    tft_write_cmd(0x2B);        //TFT_PASET
    tft_write_data(BYTE1(y0));
    tft_write_data(BYTE0(y0)&0XFF);
    tft_write_data(BYTE1(y1));
    tft_write_data(BYTE0(y1)&0XFF);
    tft_write_end();
}

AT(.com_text.tft_spi)
void tft_write_data_start(void)
{
    tft_write_cmd(0x2C);
#if (GUI_MODE_SELECT == MODE_3WIRE_9BIT)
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

void st7789v_display_point(uint16_t x1, uint16_t y1, uint16_t color)
{
//    TFT_SPI_DATA_EN();
    delay_5ms(200);
    printf("st7789w3_display_point_test_nomal\n");
    tft_set_window(0, 0, x1, y1);
    tft_frame_start();
    for (int x = 0;x <= x1; x++){
        for (int y = 0; y <= y1; y++){
            WDT_CLR();
            WriteData(color >> 8);
            WriteData(color);
        }
    }
    tft_write_end();

}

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


#define WriteComm(v) tft_write_cmd(v)

void tft_st7789v_init(void)
{
    printf("tft_st7789v_init\n");
    delay_ms(150);

	WriteComm(0x11);

	delay_ms(120);                //Delay 120ms

    WriteComm(0x36);
    WriteData(0x00);
    WriteComm(0x3a);
    WriteData(0x05);
    //--------------------------------ST7789V Frame rate setting----------------------------------//
    WriteComm(0xb2);
    WriteData(0x0c);
    WriteData(0x0c);
    WriteData(0x00);
    WriteData(0x33);
    WriteData(0x33);
    WriteComm(0xb7);
    WriteData(0x35);        //VGH=13V, VGL=-10.4V
    //----------------------------------------------------------------------------------------------------//
    WriteComm(0xbb);
    WriteData(0x36);// VCOM
    WriteComm(0xc0);
    WriteData(0x2c);
    WriteComm(0xc2);
    WriteData(0x01);
    WriteComm(0xc3);
    WriteData(0x12);// GVDD=3.95V
    WriteComm(0xc4);
    WriteData(0x20);
    WriteComm(0xc6);
    WriteData(0x0f);
    WriteComm(0xd0);
    WriteData(0xa4);
    WriteData(0xa1);
    //----------------------------------------------------------------------------------------------------//
    WriteComm(0xe0);       //gamma setting
    WriteData(0xd0);
    WriteData(0x00);
    WriteData(0x05);
    WriteData(0x0e);
    WriteData(0x15);
    WriteData(0x0d);
    WriteData(0x37);
    WriteData(0x43);
    WriteData(0x47);
    WriteData(0x09);
    WriteData(0x15);
    WriteData(0x12);
    WriteData(0x16);
    WriteData(0x19);

    WriteComm(0xe1);
    WriteData(0xd0);
    WriteData(0x00);
    WriteData(0x05);
    WriteData(0x0d);
    WriteData(0x0c);
    WriteData(0x06);
    WriteData(0x2d);
    WriteData(0x44);
    WriteData(0x40);
    WriteData(0x0e);
    WriteData(0x1c);
    WriteData(0x18);
    WriteData(0x16);
    WriteData(0x19);

    WriteComm(0x29);       //display on
    delay_ms(120);
    WriteComm(0x2c);
//*************************
//    delay_ms(10);
//    WriteComm(0x11);
//    delay_ms(10);
//    WriteComm(0x21);
//
//    WriteComm(0xB1);     //Normal mode
//    WriteData(0x05);
//    WriteData(0x3A);
//    WriteData(0x3A);
//
//    WriteComm(0xB2);     //Idle mode
//    WriteData(0x05);
//    WriteData(0x3A);
//    WriteData(0x3A);
//
//    WriteComm(0xB3);     //Partial mode
//    WriteData(0x05);
//    WriteData(0x3A);
//    WriteData(0x3A);
//    WriteData(0x05);
//    WriteData(0x3A);
//    WriteData(0x3A);
//
//    WriteComm(0xB4);     //Dot inversion
//    WriteData(0x03);
//
//    WriteComm(0xC0);     //AVDD GVDD
//    WriteData(0x62);
//    WriteData(0x02);
//    WriteData(0x04);
//
//    WriteComm(0xC1);     //VGH VGL
//    WriteData(0xC0);   //C0
//
//    WriteComm(0xC2);     //Normal Mode
//    WriteData(0x0D);
//    WriteData(0x00);
//
//    WriteComm(0xC3);     //Idle
//    WriteData(0x8D);
//    WriteData(0x6A);
//
//    WriteComm(0xC4);     //Partial+Full
//    WriteData(0x8D);
//    WriteData(0xEE);
//
//    WriteComm(0xC5);     //VCOM
//    WriteData(0x0E);
//
//    WriteComm(0xE0);     //positive gamma
//    WriteData(0x10);
//    WriteData(0x0E);
//    WriteData(0x02);
//    WriteData(0x03);
//    WriteData(0x0E);
//    WriteData(0x07);
//    WriteData(0x02);
//    WriteData(0x07);
//    WriteData(0x0A);
//    WriteData(0x12);
//    WriteData(0x27);
//    WriteData(0x37);
//    WriteData(0x00);
//    WriteData(0x0D);
//    WriteData(0x0E);
//    WriteData(0x10);
//
//    WriteComm(0xE1);     //negative gamma
//    WriteData(0x10);
//    WriteData(0x0E);
//    WriteData(0x03);
//    WriteData(0x03);
//    WriteData(0x0F);
//    WriteData(0x06);
//    WriteData(0x02);
//    WriteData(0x08);
//    WriteData(0x0A);
//    WriteData(0x13);
//    WriteData(0x26);
//    WriteData(0x36);
//    WriteData(0x00);
//    WriteData(0x0D);
//    WriteData(0x0E);
//    WriteData(0x10);
//
//    /* WriteComm(0xFC); */
//    /* WriteData(0x80); */
//
//    WriteComm(0x3A);
//    WriteData(0x05);
//
//    WriteComm(0x36);
//#if LCD_DISPLAY_DIRECTION
//    /* WriteData(0x08); */
//    WriteData(0xC8);
//#else
//    /* WriteData(0x78); */
//    WriteData(0xA8);
//#endif
//    // WriteComm(0x21);     //Display inversion
//    WriteComm(0x29);     //Display on

}

#endif

