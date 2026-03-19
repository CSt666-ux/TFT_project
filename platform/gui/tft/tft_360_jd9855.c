#include "include.h"
// 320 * 385

//#define Delay(ms) bsp_spide_cs(1);delay_ms(ms)

#if (GUI_SELECT == GUI_TFT_JD9855)


#define WriteData(v) tft_write_data(v)
#define CommEnd()    tft_write_end()
// cmd 12h 1:cmd      4:addr/data
// cmd 32h 1:cmd/addr 4:data
// cmd 02h 1:cmd      1:addr/data
#define WriteComm12(v) \
({                   \
bsp_spide_cs(1);         \
bsp_spide_cs(0);         \
bsp_spide_bus_mode(SPIDE_1IO);   \
bsp_spide_snd_byte(0x12);\
bsp_spide_bus_mode(SPIDE_4IO);   \
bsp_spide_snd_byte(0x00);\
bsp_spide_snd_byte(v);   \
bsp_spide_snd_byte(0x00);\
})
#define WriteComm32(v) \
({                   \
bsp_spide_cs(1);         \
bsp_spide_cs(0);         \
bsp_spide_bus_mode(SPIDE_1IO);   \
bsp_spide_snd_byte(0x32);\
bsp_spide_snd_byte(0x00);\
bsp_spide_snd_byte(v);   \
bsp_spide_snd_byte(0x00);\
bsp_spide_bus_mode(SPIDE_4IO);   \
})
#define WriteComm02(v) \
({                   \
bsp_spide_cs(1);         \
bsp_spide_cs(0);         \
bsp_spide_bus_mode(SPIDE_1IO);   \
bsp_spide_snd_byte(0x02);\
bsp_spide_snd_byte(0x00);\
bsp_spide_snd_byte(v);   \
bsp_spide_snd_byte(0x00);\
})
#define ReadComm03(v) \
({                   \
bsp_spide_cs(1);         \
bsp_spide_cs(0);         \
bsp_spide_bus_mode(SPIDE_1IO);   \
bsp_spide_snd_byte(0x03);\
bsp_spide_snd_byte(0x00);\
bsp_spide_snd_byte(v);   \
bsp_spide_snd_byte(0x00);\
})

//0x02: 1CMD 1ADDR 1DATA
AT(.com_text.tft_spi)
void tft_write_cmd(u8 cmd)
{
    TFT_SPI_CS_DIS();
    delay_us(1);
    TFT_SPI_CS_EN();
    DESPICON &= ~BIT(3);                        //1BIT
    tft_spi_sendbyte(0x02);
    tft_spi_sendbyte(0x00);
    tft_spi_sendbyte(cmd);
    tft_spi_sendbyte(0x00);
}

//0x12: 1CMD 4ADDR 4DATA
AT(.com_text.tft_spi)
void tft_write_cmd12(u8 cmd)
{
    TFT_SPI_CS_DIS();
    delay_us(1);
    TFT_SPI_CS_EN();
    DESPICON &= ~BIT(3);                        //1BIT
    tft_spi_sendbyte(0x12);
    DESPICON |= BIT(3);                         //4BIT
    tft_spi_sendbyte(0x00);
    tft_spi_sendbyte(cmd);
    tft_spi_sendbyte(0x00);
}

//0x03: 1CMD 1ADDR 1DATA
AT(.com_text.tft_spi)
void tft_read_cmd(u8 cmd)
{
    TFT_SPI_CS_DIS();
    delay_us(1);
    TFT_SPI_CS_EN();
    DESPICON &= ~BIT(3);                        //1BIT
    tft_spi_sendbyte(0x03);
    tft_spi_sendbyte(0x00);
    tft_spi_sendbyte(cmd);
    tft_spi_sendbyte(0x00);
}

AT(.com_text.tft_spi)
void tft_write_data(u8 data)
{
    tft_spi_sendbyte(data);
}

AT(.com_text.tft_spi)
void tft_write_end()
{
    TFT_SPI_CS_DIS();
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
    tft_write_data(BYTE0(x0));
    tft_write_data(BYTE1(x1));
    tft_write_data(BYTE0(x1));

    tft_write_cmd(0x2B);        //TFT_PASET
    tft_write_data(BYTE1(y0));
    tft_write_data(BYTE0(y0));
    tft_write_data(BYTE1(y1));
    tft_write_data(BYTE0(y1));
    tft_write_end();
}

AT(.com_text.tft_spi)
void tft_write_data_start(void)
{
    tft_write_cmd12(0x2C);      //TFT_RAMWR
}



void tft_write_cmd(u8 cmd);
void tft_write_data(u8 data);
void tft_write_end(void);

#define WriteComm(v) tft_write_cmd(v)
#define ReadComm(v)  ReadComm03(v)


//0x03: 2bit
AT(.com_text.tft_spi)
void tft_read_id_cmd(u8 cmd)
{
    TFT_SPI_CS_DIS();
    delay_us(1);
    TFT_SPI_CS_EN();
    DESPICON = (DESPICON & ~(0x03<<2)) | (0x00<<2); //1data in 1data out
    tft_spi_sendbyte(0x03);
    tft_spi_sendbyte(0x00);
    tft_spi_sendbyte(cmd);
    tft_spi_sendbyte(0x00);
}

uint32_t tft_read_id(void)
{
    u32 despicon = DESPICON;
    uint32_t id = 0;
    tft_read_id_cmd(0x04);
    id = tft_spi_getbyte();
    id = (id << 8) + tft_spi_getbyte();
    id = (id << 8) + tft_spi_getbyte();
    id = (id << 8) + tft_spi_getbyte();
    tft_write_end();
    DESPICON = despicon;
    return id;
}

void tft_360_jd9855_init(void)
{
    printf("tft_360_jd9855_init\n");




delay_ms(10);
WriteComm(0xDE);
WriteData(0x00);

WriteComm(0xDF);
WriteData(0x98);
WriteData(0x55);

WriteComm(0xCE);
WriteData(0x0D);
WriteData(0x00);

WriteComm(0xB2);
WriteData(0x30);

WriteComm(0xB7);
WriteData(0x01);
WriteData(0x35);
WriteData(0x01);
WriteData(0x5D);

WriteComm(0xBB);
WriteData(0x1B);
WriteData(0x64);
WriteData(0xE3);
WriteData(0x34);
WriteData(0x3E);
WriteData(0xF3);

WriteComm(0xBC);
WriteData(0x00);
WriteData(0x18);
WriteData(0xF3);
WriteData(0xC0);

WriteComm(0xC0);
WriteData(0x22);
WriteData(0xC1);

WriteComm(0xC3);
WriteData(0x00);
WriteData(0x02);
WriteData(0x2A);
WriteData(0x0B);
WriteData(0x08);
WriteData(0x47);
WriteData(0x08);
WriteData(0x04);
WriteData(0x62);
WriteData(0x30);
WriteData(0x30);

WriteComm(0xC4);
WriteData(0x40);
WriteData(0x00);
WriteData(0xAD);
WriteData(0x68);
WriteData(0x43);
WriteData(0x07);
WriteData(0x04);
WriteData(0x16);
WriteData(0x43);
WriteData(0x07);
WriteData(0x04);


WriteComm(0xC8);
WriteData(0x3F);
WriteData(0x2E);
WriteData(0x24);
WriteData(0x1F);
WriteData(0x20);
WriteData(0x21);
WriteData(0x1D);
WriteData(0x1D);
WriteData(0x1D);
WriteData(0x1C);
WriteData(0x19);
WriteData(0x0E);
WriteData(0x0B);
WriteData(0x07);
WriteData(0x03);
WriteData(0x02);
WriteData(0x3F);
WriteData(0x2E);
WriteData(0x24);
WriteData(0x1F);
WriteData(0x20);
WriteData(0x21);
WriteData(0x1D);
WriteData(0x1D);
WriteData(0x1D);
WriteData(0x1C);
WriteData(0x19);
WriteData(0x0E);
WriteData(0x0B);
WriteData(0x07);
WriteData(0x03);
WriteData(0x02);

WriteComm(0xD3);
WriteData(0x28);
WriteData(0x13);

WriteComm(0xD9);
WriteData(0x00);
WriteData(0x00);
WriteData(0xFF);
WriteData(0x00);
WriteData(0xF0);
WriteData(0x00);

WriteComm(0xDE);
WriteData(0x01);

WriteComm(0xB7);
WriteData(0x13);
WriteData(0xE7);
WriteData(0x64);
WriteData(0x39);
WriteData(0x06);
WriteData(0x36);
WriteData(0x19);
WriteData(0x1C);

WriteComm(0xBE);
WriteData(0x00);

WriteComm(0xC1);
WriteData(0x04);
WriteData(0x4A);
WriteData(0x90);
WriteData(0x08);

WriteComm(0xC2);
WriteData(0x00);
WriteData(0x16);
WriteData(0xDA);
WriteData(0xE7);

WriteComm(0xC4);
WriteData(0x72);
WriteData(0x12);

WriteComm(0xC7);
WriteData(0x00);
WriteData(0x00);
WriteData(0x09);
WriteData(0x3D);
WriteData(0x09);
WriteData(0x3D);

WriteComm(0xC8);
WriteData(0x00);
WriteData(0x00);
WriteData(0x0B);
WriteData(0x3D);
WriteData(0x16);
WriteData(0x39);

WriteComm(0xC9);
WriteData(0x00);
WriteData(0x0A);
WriteData(0x08);
WriteData(0x06);
WriteData(0x04);

WriteComm(0xCA);
WriteData(0x1E);
WriteData(0x1F);
WriteData(0x10);
WriteData(0x17);
WriteData(0x18);

WriteComm(0xCB);
WriteData(0x01);
WriteData(0x0B);
WriteData(0x09);
WriteData(0x07);
WriteData(0x05);

WriteComm(0xCC);
WriteData(0x1E);
WriteData(0x1F);
WriteData(0x11);
WriteData(0x17);
WriteData(0x18);

WriteComm(0xCD);
WriteData(0x31);
WriteData(0x25);
WriteData(0x27);
WriteData(0x29);
WriteData(0x2B);

WriteComm(0xCE);
WriteData(0x3F);
WriteData(0x3E);
WriteData(0x21);
WriteData(0x37);
WriteData(0x38);

WriteComm(0xCF);
WriteData(0x30);
WriteData(0x24);
WriteData(0x26);
WriteData(0x28);
WriteData(0x2A);

WriteComm(0xD0);
WriteData(0x3F);
WriteData(0x3E);
WriteData(0x20);
WriteData(0x37);
WriteData(0x38);

WriteComm(0xD1);
WriteData(0x06);
WriteData(0x30);
WriteData(0xA5);
WriteData(0xDB);
WriteData(0x30);

WriteComm(0xD3);
WriteData(0x3B);
WriteData(0x08);
WriteData(0x00);
WriteData(0x00);
WriteData(0x00);
WriteData(0x00);

WriteComm(0xD4);
WriteData(0x67);
WriteData(0x00);
WriteData(0x00);
WriteData(0x01);
WriteData(0x00);
WriteData(0x01);

WriteComm(0xD5);
WriteData(0x10);
WriteData(0x10);
WriteData(0x07);
WriteData(0x07);
WriteData(0x0F);
WriteData(0x94);
WriteData(0x26);

WriteComm(0xD6);
WriteData(0x00);
WriteData(0x00);
WriteData(0x40);

WriteComm(0xD7);
WriteData(0x01);
WriteData(0x84);
WriteData(0x20);

WriteComm(0xDE);
WriteData(0x02);

WriteComm(0xB6);
WriteData(0x1C);

WriteComm(0xDE);
WriteData(0x00);

WriteComm(0x4D);
WriteData(0x00);

WriteComm(0x4E);
WriteData(0x00);

WriteComm(0x4F);
WriteData(0x00);

WriteComm(0x4C);
WriteData(0x01);
delay_ms(10);

WriteComm(0x4C);
WriteData(0x00);

WriteComm(0x2A);
WriteData(0x00);
WriteData(0x00);
WriteData(0x01);
WriteData(0x68);

WriteComm(0x2B);
WriteData(0x00);
WriteData(0x00);
WriteData(0x01);
WriteData(0x68);

WriteComm(0x35);

WriteComm(0x36);
WriteData(0x00);

WriteComm(0x3A);
WriteData(0x55);

WriteComm(0x11);
CommEnd();
delay_ms(120);

WriteComm(0x29);
delay_ms(10);
CommEnd();
}

#endif
