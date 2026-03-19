#include "include.h"
#include "func.h"

#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif

///saradc中断回调（需要放入comm区，处理速度要快）---------------------------------------
AT(.com_rodata.irq)
const char str_sadc[] = "adc_val:0x%x\n";

AT(.com_text.irq)
void saradc_isr_callback(void)
{
    GPIOECLR = BIT(3);  //PE3拉低（用于逻辑分析仪抓取测量时间）
    printf(str_sadc, saradc_cb.sfr[ADCCH_PE6]); //打印PE6-adc测量值

    bsp_pwm_disable(GPIO_PB2);  //关闭PB2的PWM输出
    bsp_pwm_freq_set(30000);    //PWM频率30kHz
    bsp_pwm_duty_set(GPIO_PF1, 40, 0);  //PF1输出PWM占空比调节为40%
}
///----------------------------------------------------------------------------------------

typedef struct f_adc_pwm_demo_t_ {

} f_adc_pwm_demo_t;

//创建ADC、PWM示例窗体，创建窗体中不要使用功能结构体 func_cb.f_cb
compo_form_t *func_adc_pwm_demo_form_create(void)
{
    //新建窗体和背景
    compo_form_t *frm = compo_form_create(true);

	//创建文本
    compo_textbox_t *txt = compo_textbox_create(frm, 16);
    compo_textbox_set_pos(txt, GUI_SCREEN_CENTER_X, GUI_SCREEN_CENTER_Y);
    compo_textbox_set(txt, "PWM_ADC_demo");

    return frm;
}

//ADC、PWM示例功能事件处理
static void func_adc_pwm_demo_process(void)
{
    func_process();
}

//ADC、PWM示例功能消息处理
static void func_adc_pwm_demo_message(size_msg_t msg)
{
    static u32 pwm_freq = 20000;
    switch (msg) {
    case KU_BACK:
        pwm_freq = (pwm_freq == 20000) ? 40000 : 20000;
        bsp_pwm_freq_set(pwm_freq); //设置PWM公用频率
        break;

    case KU_RIGHT:
        bsp_pwm_duty_set(GPIO_PF1, 80, 0);  //打开PF1口pwm，占空比80%
        bsp_pwm_duty_set(GPIO_PB2, 10, 0);  //打开PB2口pwm，占空比10%
        break;

    case KU_LEFT:
        printf("saradc_kick:PE6(CH11) pulse:PE3\n");
        GPIOEFEN &= ~BIT(3);
        GPIOEDE |= BIT(3);
        GPIOEDIR &= ~BIT(3);
        GPIOESET = BIT(3);  //PE3拉高（用于逻辑分析仪抓取测量时间）
        saradc_kick_start_do(BIT(ADCCH_PE6), 0, 1); //kick adc-PE6，中断on
        break;

    case MSG_CTP_SHORT_RIGHT:
        func_backing_to();
        break;

    default:
        func_message(msg);
        break;
    }
}

//进入ADC、PWM示例功能
static void func_adc_pwm_demo_enter(void)
{
    func_cb.f_cb = func_zalloc(sizeof(f_adc_pwm_demo_t));
    func_cb.frm_main = func_adc_pwm_demo_form_create();
}

//退出ADC、PWM示例功能
static void func_adc_pwm_demo_exit(void)
{
}

//ADC、PWM示例功能
void func_adc_pwm_demo(void)
{
    printf("%s\n", __func__);
    func_adc_pwm_demo_enter();
    while (func_cb.sta == FUNC_ADC_PWM_DEMO) {
        func_adc_pwm_demo_process();
        func_adc_pwm_demo_message(msg_dequeue());
    }
    func_adc_pwm_demo_exit();
}
