#include "wt_bsp_gpio.h"
#include "wt_global_usage.h"

#define BSP_GPIO_LOG_EN     1
#if BSP_GPIO_LOG_EN
#define BSP_GPIO_LOG(x,...)      printf("[WT_BSP_GPIO]"x"\n",##__VA_ARGS__)
#else
#define BSP_GPIO_LOG(...)
#endif
/*-------------------------------

GPIOxFEN 0:普通IO 1:其他功能复用
GPIOxDE  0:模拟IO 1:数字IO
GPIOxDIR 0:输出   1:输入
GPIOx    input: 读取得到引脚高低电平状态
         output:写入设置引脚高低输出
GPIOADRV 0:输出驱动8mA 1:输出驱动32mA (IO为数字输出时有效)
GPIOxPU      10k上拉
GPIOxPD      10k下拉
GPIOxPU200k  200k上拉
...
GPIOxPU300   300欧上拉
...
--------------------------------*/
static void bsp_set_gpio_status(u8 gpio,u8 pin,u8 mode)
{
    switch(gpio)
    {
        case WT_GPIOA:
            GPIOAPD &= ~BIT(pin);
            GPIOAPU &= ~BIT(pin);
            GPIOAFEN &= ~BIT(pin);
            GPIOADE  |= BIT(pin);
            GPIOADIR =  mode == OUTPUT ? (GPIOADIR &= ~BIT(pin)):(GPIOADIR |= BIT(pin));

            break;
        case WT_GPIOB:
            GPIOBPD &= ~BIT(pin);
            GPIOBPU &= ~BIT(pin);
            GPIOBFEN &= ~BIT(pin);
            GPIOBDE  |= BIT(pin);
            GPIOBDIR =  mode == OUTPUT ? (GPIOBDIR &= ~BIT(pin)):(GPIOBDIR |= BIT(pin));
            break;
        case WT_GPIOE:
            GPIOEPD &= ~BIT(pin);
            GPIOEPU &= ~BIT(pin);
            GPIOEFEN &= ~BIT(pin);
            GPIOEDE  |= BIT(pin);
            GPIOEDIR =  mode == OUTPUT ? (GPIOEDIR &= ~BIT(pin)):(GPIOEDIR |= BIT(pin));
            break;
        case WT_GPIOF:
            GPIOFPD &= ~BIT(pin);
            GPIOFPU &= ~BIT(pin);
            GPIOFFEN &= ~BIT(pin);
            GPIOFDE  |= BIT(pin);
            GPIOFDIR =  mode == OUTPUT ? (GPIOFDIR &= ~BIT(pin)):(GPIOFDIR |= BIT(pin));
            break;
    }
}
static void bsp_set_in_up_down(u8 gpio,u8 pin,u8 up_down)
{
    switch(gpio)
    {
        case WT_GPIOA:
            if(up_down) GPIOAPU |=  BIT(pin);
            else        GPIOAPD &= ~BIT(pin);
            break;
        case WT_GPIOB:
            if(up_down) GPIOBPU |=  BIT(pin);
            else        GPIOBPD &= ~BIT(pin);
            break;
        case WT_GPIOE:
            if(up_down) GPIOEPU |=  BIT(pin);
            else        GPIOEPD &= ~BIT(pin);
            break;
        case WT_GPIOF:
            if(up_down) GPIOFPU |=  BIT(pin);
            else        GPIOFPD &= ~BIT(pin);
            break;
    }
}
static void bsp_set_gpio_out_status(u8 gpio,u8 pin,u8 val)
{
     switch(gpio)
    {
        case WT_GPIOA:
            GPIOA = val == 1 ? (GPIOA |= BIT(pin)) : (GPIOA &= ~BIT(pin));
            break;
        case WT_GPIOB:
            GPIOB = val == 1 ? (GPIOB |= BIT(pin)) : (GPIOB &= ~BIT(pin));
            break;
        case WT_GPIOE:
            GPIOE = val == 1 ? (GPIOE |= BIT(pin)) : (GPIOE &= ~BIT(pin));
            break;
        case WT_GPIOF:
            GPIOF = val == 1 ? (GPIOF |= BIT(pin)) : (GPIOF &= ~BIT(pin));
            break;
    }
}

static bool bsp_read_gpio_status(u8 gpio,u8 pin)
{
    bool result = 0;
    switch(gpio)
    {
        case WT_GPIOA:
            result = (GPIOA&BIT(pin));
            break;
        case WT_GPIOB:
            result = (GPIOB&BIT(pin));
            break;
        case WT_GPIOE:
            result = (GPIOE&BIT(pin));
            break;
        case WT_GPIOF:
            result = (GPIOF&BIT(pin));
            break;
    }
    return result;
}

u8 bsp_gpio_set_output(u8 gpio,u8 pin,u8 val)
{
    if(gpio>=WT_GPIO_MAX) return 1;
    bsp_set_gpio_status(gpio,pin,OUTPUT);
    bsp_set_gpio_out_status(gpio,pin,val);

}
u8 bsp_gpio_set_input(u8 gpio,u8 pin,u8 up_down)
{
    if(gpio>=WT_GPIO_MAX) return 1;
    bsp_set_gpio_status(gpio,pin,INPUT);
    bsp_set_in_up_down(gpio,pin,up_down);
}
u8 bsp_gpio_set_output_val(u8 gpio,u8 pin ,u8 val)
{
    if(gpio>=WT_GPIO_MAX) return 1;
    bsp_set_gpio_out_status(gpio,pin,val);
}
u8 bsp_gpio_read_val(u8 gpio,u8 pin)
{
    if(gpio>=WT_GPIO_MAX) return 1;
    return bsp_read_gpio_status(gpio,pin);
}
