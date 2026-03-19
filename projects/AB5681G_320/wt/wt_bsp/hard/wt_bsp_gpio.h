#ifndef WT_BSP_GPIO_H
#define WT_BSP_GPIO_H
#include "include.h"


u8 bsp_gpio_set_output(u8 gpio,u8 pin,u8 val);//设置单个引脚为输出模式
u8 bsp_gpio_set_input(u8 gpio,u8 pin,u8 up_down);
u8 bsp_gpio_set_output_val(u8 gpio,u8 pin,u8 val);
u8 bsp_gpio_read_val(u8 gpio,u8 pin);



#endif//WT_BSP_GPIO_H
