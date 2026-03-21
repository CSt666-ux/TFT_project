# WT250818 BLE SDK 应用手册 (函数详解版)

## 目录

1. [概述](#1-概述)
2. [目录结构](#2-目录结构)
3. [核心函数详解](#3-核心函数详解)
4. [Port层接口函数](#4-port层接口函数)
5. [功能模块函数](#5-功能模块函数)
6. [GUI组件函数](#6-gui组件函数)
7. [BLE蓝牙函数](#7-ble蓝牙函数)
8. [串口通信函数](#8-串口通信函数)
9. [示例代码](#9-示例代码)

---

## 1. 概述

### 1.1 芯片特性
- **芯片型号**: WT250818 (AB5680)
- **屏幕分辨率**: 320x385 60Hz
- **数据量**: 14.784MByte
- **系统时钟**: 88M/132M/144M/176M/192M

### 1.2 项目结构
```
projects/AB5681G_320/
├── main.c           # 程序入口
├── config.c         # 配置函数
├── port/            # 硬件端口配置
├── functions/       # 应用功能模块
├── wt/              # 手表应用层
├── plugin/          # 插件
└── i18n/           # 多语言
```

---

## 2. 目录结构

| 目录 | 说明 |
|------|------|
| `port/` | TFT屏、CTP触控、按键等硬件引脚配置 |
| `functions/` | 功能模块(时钟、蓝牙、充电、图片等) |
| `wt/wt_app/` | 手表应用核心(串口通信、蓝牙转发) |
| `wt/wt_bsp/` | 手表BSP层(UI、动画、串口、升级) |
| `wt/wt_hub/` | 手表中控层(消息处理、定时器、音乐) |
| `plugin/` | EQ音效、多语言插件 |

---

## 3. 核心函数详解

### 3.1 main.c - 程序入口

#### `int main(void)`
程序主入口函数

```c
int main(void)
{
    u32 rst_reason, rtccon10;

    rst_reason = LVDCON;        // 获取复位原因
    rtccon10 = RTCCON10;
    printf("Hello AB5680: %08x\n", rst_reason);

    // 复位原因判断
    if (rst_reason & BIT(24)) {
        printf("SW reset\n");           // 软件复位
        bsp_rtc_recode_set(1);
    } else if (rst_reason & BIT(19)) {
        if (rtccon10 & BIT(10)) {
            printf("WKO10S reset\n");  // 按键唤醒复位
        } else {
            printf("RTC_WDT reset\n"); // RTC看门狗复位
        }
    } else if (rst_reason & BIT(18)) {
        printf("WKUP reset\n");         // 唤醒复位
    } else if (rst_reason & BIT(17)) {
        printf("VUSB reset\n");         // USB供电复位
    } else if (rst_reason & BIT(16)) {
        printf("WDT reset\n");          // 看门狗复位
    }

    bsp_sys_init();              // 系统初始化
    func_run();                  // 运行功能
    return 0;
}
```

#### `void update_complete(int mode)`
OTA升级完成回调

```c
void update_complete(int mode)
{
    bsp_update_init();
    if (mode == 0) {
        WDT_DIS();               // 禁用看门狗
        while (1);              // 死循环
    }
    WDT_RST();                   // 复位看门狗
}
```

---

## 4. Port层接口函数

### 4.1 port_tft.c - TFT屏幕引脚配置

#### `void port_tft_init(void)`
TFT屏幕引脚初始化 - 配置屏幕的CS、CLK、D0-D3数据引脚

```c
void port_tft_init(void)
{
    GPIOAFEN &= ~BIT(5);                        // CS 引脚配置
    GPIOADE  |=  BIT(5);
    GPIOASET  =  BIT(5);
    GPIOADIR &= ~BIT(5);

    GPIOAFEN |=  BIT(4);                        // CLK 时钟引脚
    GPIOADE  |=  BIT(4);
    GPIOACLR  =  BIT(4);
    GPIOADIR &= ~BIT(4);

#if (GUI_MODE_SELECT == MODE_4WIRE_8BIT || GUI_MODE_SELECT == MODE_3WIRE_9BIT_2LINE)
    GPIOAFEN |= BIT(2);                         // D0 (8位模式)
    GPIOADE  |= BIT(2);
    GPIOADIR |= BIT(2);
    DC_ENABLE();
#else
    // 4位模式: D0/D1/D2/D3
    GPIOAFEN |= (BIT(2)|BIT(3)|BIT(1)|BIT(0));
    GPIOADE  |= (BIT(2)|BIT(3)|BIT(1)|BIT(0));
    GPIOADIR |= (BIT(2)|BIT(3)|BIT(1)|BIT(0));
#endif

    FUNCMCON2 = BIT(28);                        // 功能复用配置
}
```

#### `void port_tft_reset(void)`
TFT屏幕复位 - 通过GPIO控制屏幕复位引脚

```c
void port_tft_reset(void)
{
    GPIOBFEN &= ~BIT(1);                        // RESET 引脚
    GPIOBDE  |= BIT(1);
    GPIOBSET = BIT(1);
    GPIOBDIR &= ~BIT(1);
    GPIOBCLR = BIT(1);                          // 输出低电平
    delay_ms(10);                               // 延时10ms
    GPIOBSET = BIT(1);                          // 输出高电平
    delay_ms(10);
}
```

#### `void port_tft_exit(void)`
TFT屏幕退出 - 释放引脚资源

```c
void port_tft_exit(void)
{
    GPIOADE  &= ~(BIT(2)|BIT(3)|BIT(1)|BIT(0)|BIT(4)|BIT(5)|BIT(7));
    GPIOADIR |= (BIT(2)|BIT(3)|BIT(1)|BIT(0)|BIT(4)|BIT(5)|BIT(7));
}
```

---

### 4.2 port_ctp.c - 触控屏配置

#### `void port_ctp_init(void)`
CTP触控屏引脚初始化 - 配置I2C触控屏的RST、SCL、SDA引脚

**QFN40封装:**
```c
void port_ctp_init(void)
{
    GPIOBDIR &= ~BIT(7);                            // RST 复位脚
    GPIOBSET = BIT(7);
    GPIOBDE |= BIT(7);
    GPIOBFEN &= ~BIT(7);

    GPIOBDIR |= BIT(6) | BIT(5);                    // SCL SDA
    GPIOBPU |= BIT(6) | BIT(5);
    GPIOBDE |= BIT(6) | BIT(5);
    GPIOBFEN |= BIT(6) | BIT(5);
    FUNCMCON2 = (4 << 12);                          // IIC1 G5
}
```

**QFN32封装 (5682C):**
```c
void port_ctp_init(void)
{
    GPIOEDIR &= ~BIT(3);                            // RST  PE3
    GPIOESET = BIT(3);
    GPIOEDE |= BIT(3);
    GPIOEFEN &= ~BIT(3);

    GPIOFDIR |= BIT(1) | BIT(2);                    // SCL SDA  PF1 PF2
    GPIOFPU |= BIT(1) | BIT(2);
    GPIOFDE |= BIT(1) | BIT(2);
    GPIOFFEN |= BIT(1) | BIT(2);
    FUNCMCON2 = (5 << 12);                          // IIC1 G5
}
```

---

### 4.3 port_key.c - 按键配置

#### `void io_key_init(void)`
IO按键初始化

```c
void io_key_init(void)
{
    GPIOFDE  |= BIT(1) | BIT(2);    // 使能GPIO功能
    GPIOFDIR |= BIT(1) | BIT(2);    // 设置为输出
    GPIOFPU  |= BIT(1) | BIT(2);   // 开启上拉
}
```

#### `u8 get_iokey(void)`
获取IO按键值

```c
u8 get_iokey(void)
{
    u8 key_val = NO_KEY;

    if (!(GPIOF & BIT(1))) {
        key_val = KEY_BACK;                 // KEY0
    } else if (!(GPIOF & BIT(2))) {
        key_val = KEY_LEFT;                 // KEY1
    } else {
        GPIOFDIR &= ~BIT(1);
        GPIOFCLR = BIT(1);
        delay_us(6);
        if (!(GPIOF & BIT(2))) {
            key_val = KEY_RIGHT;            // 两IO的中间键 KEY2
        }
        GPIOFDIR |= BIT(1);
    }
    return key_val;
}
```

#### 按键表配置
```c
// ADC按键表
const adkey_tbl_t adkey_table[] = {
    {0x0A, KEY_BACK},               // BACK    0R
    {0x20, KEY_LEFT},               // LEFT    1K
    {0x35, KEY_RIGHT},              // RIGHT   2K
    {0xFF, NO_KEY},                 // END
};

// 电源按键表
const adkey_tbl_t pwrkey_table[6] = {
    {0x08, NO_KEY},                 // LEFT    0R
    {0x3A, NO_KEY},                 // RIGHT   12K
    {0x7B, NO_KEY},                 // BACK    47K
    {0xFF, NO_KEY},
};
```

---

## 5. 功能模块函数

### 5.1 func.c - 功能管理

#### `void func_run(void)`
运行功能主入口

#### `void func_process(void)`
功能主循环处理

```c
void func_process(void)
{
    WDT_CLR();                                    // 清除看门狗

    // GUI未休眠时更新组件
    if (!sys_cb.gui_sleep_sta) {
        compo_update();                           // 更新组件
        gui_process();                            // 刷新UI
    }

#if OPUS_ENC_EN
    if (bsp_opus_is_encode()) {
        reset_sleep_delay_all();
        // OPUS编码处理
    }
#endif
    co_timer_pro(false);
    bsp_sensor_step_pro_isr();                   // 传感器步数处理
}
```

#### 功能注册表
```c
// 功能创建表
const func_t tbl_func_create[] = {
    {FUNC_ADC_PWM_DEMO,    func_adc_pwm_demo_form_create},
    {FUNC_PICTURE_DEMO,   func_picture_form_create},
};

// 功能入口表
const func_t tbl_func_entry[] = {
    {FUNC_ADC_PWM_DEMO,    func_adc_pwm_demo},
    {FUNC_PICTURE_DEMO,   func_picture_demo},
    {FUNC_BT_DUT,          func_bt_dut},
    {FUNC_IDLE,            func_idle},
    {FUNC_OTA_UI_MODE,     func_ota_ui},
};
```

---

### 5.2 wt_app_uart.c - 串口应用

#### `void wt_app_uart_init(void)`
手表应用串口初始化 - 初始化HS UART、UART1、BLE串口

```c
void wt_app_uart_init(void)
{
    wt_key_init();                                // 按键初始化
    bsp_pwm_freq_set(1000);                       // PWM频率1KHz
    bsp_pwm_duty_set(GPIO_PB5,0,0);               // PWM1
    bsp_pwm_duty_set(GPIO_PB6,0,0);               // PWM2
    bsp_pwm_duty_set(GPIO_PB7,0,0);               // PWM3

    // 环形缓冲区初始化
    hub_cbuf_init(&u_mas_t,0,uart_master_cbuf,UART_RX_BUF_LEN,"hsuart");
    hub_cbuf_init(&u_spe_t,1,uart_speech_chip_cbuf,UART_SPEECH_BUF_LEN,"uart1");
    hub_cbuf_init(&u_ble_t,2,uart_ble_chip_cbuf,UART_BLE_BUF_LEN,"ble");

    // HS UART配置 (主控通信)
    wt_hub_uart_t handle;
    handle.dev = WT_HSUART;
    handle.baud = 115200;
    handle.mode = 1;
    handle.rx = WT_HSUART_RX_PE3;
    handle.tx = WT_HSUART_TX_PF5;
    handle.hub_cb = hsuart_cb;
    hub_uart_init(&handle);

    // UART1配置 (语音芯片通信)
    handle.dev = WT_UART1;
    handle.baud = 115200;
    handle.rx = WT_UART1_RX_PF3;
    handle.tx = WT_UART1_TX_PF2;
    handle.hub_cb = uart1_cb;
    hub_uart_init(&handle);

    // 定时器初始化
    wt_hub_tmr_init(HW_TIMER2,1000);
    hub_tmr_t[HW_TIMER2].register_var(HW_TIMER2,&rec_time_out);
    hub_tmr_t[HW_TIMER2].register_var(HW_TIMER2,&key_time);

    wt_first_power();                             // 首次上电处理
    hub_music_init();                             // 音乐初始化
    wt_hub_ui_init();                             // UI初始化
}
```

#### `void wt_app_uart_scan(void)`
串口数据扫描处理 - 在主循环中调用

```c
void wt_app_uart_scan(void)
{
    wt_key_scan();                                // 按键扫描
    hub_music_end_play();                         // 音乐播放结束检测
    hub_ui_t.wt_singl_display();                 // 单帧UI显示
    deal_update_time_out();                       // 升级超时处理

    // 处理主控串口数据
    u16 ret = wt_app_deal_msg();
    if(ret) {
        wt_uart_process(buff_m,ret);
    }

    // 处理语音芯片串口数据
    u16 ret1 = wt_app_trans_msg();
    if(ret1) {
        wt_uart_process(buff_s,ret1);
    }

    // 处理蓝牙串口数据
    u16 ret2 = wt_app_deal_bt_msg();
    if(ret2) {
        wt_uart_process(buff_b,ret2);
    }
}
```

#### `void wt_key_scan(void)`
按键扫描 - 带消抖的按键状态机

```c
enum {IDLE, DEBOUNCE, PRESEE, RAISE, SHORT, LONG};

void wt_key_scan(void)
{
    switch(key_status)
    {
        case IDLE:
            if(KEY_DOWN) { key_status = DEBOUNCE; key_time = 0; }
            break;
        case DEBOUNCE:
            if(key_time > DEBOUNCE_TIME) {
                if(KEY_DOWN) { key_status = PRESEE; key_time = 0; }
                else { key_status = IDLE; }
            }
            break;
        case PRESEE:
            if(KEY_UP) { key_status = RAISE; }
            break;
        case RAISE:
            if(key_time < LONG_PRESEE_TIME && KEY_UP) {
                key_status = SHORT;              // 短按
            } else if(key_time > LONG_PRESEE_TIME) {
                key_status = LONG;                // 长按
            }
            break;
        case SHORT:
            key_flag = 1;
            key_status = IDLE;
            key_change_pic();                     // 切换图片
            break;
        case LONG:
            key_flag = 2;
            key_status = IDLE;
            break;
    }
}
```

---

## 6. GUI组件函数

### 6.1 组件列表

| 组件 | 头文件 | 功能 |
|------|--------|------|
| `compo_button` | compo_button.h | 按钮 |
| `compo_label` | compo_label.h | 文本标签 |
| `compo_picturebox` | compo_picturebox.h | 图片显示 |
| `compo_textbox` | compo_textbox.h | 文本框 |
| `compo_listbox` | compo_listbox.h | 列表 |
| `compo_iconlist` | compo_iconlist.h | 图标列表 |
| `compo_datetime` | compo_datetime.h | 日期时间 |
| `compo_chartbox` | compo_chartbox.h | 图表 |
| `compo_animation` | compo_animation.h | 动画 |
| `compo_rings` | compo_rings.h | 环形进度 |
| `compo_arc` | compo_arc.h | 弧形 |
| `compo_shape` | compo_shape.h | 几何形状 |

### 6.2 组件使用示例

```c
// 创建窗体
compo_form_t *frm = compo_form_create(true);

// 创建图片组件
compo_picturebox_t *pic = compo_picturebox_create(frm, IMAGE_ID);
compo_picturebox_set_pos(pic, x, y);

// 创建标签
compo_label_t *label = compo_label_create(frm, "Hello");
compo_label_set_text(label, "Text");
```

---

## 7. BLE蓝牙函数

### 7.1 主要文件

| 文件 | 功能 |
|------|------|
| `platform/bsp/bsp_ble/ble.c` | BLE核心协议栈 |
| `platform/bsp/bsp_ble/app.c` | BLE应用层 |
| `platform/bsp/bsp_app/ab_command/app_data.c` | 应用数据处理 |
| `projects/AB5681G_320/wt/wt_app/app_uart_to_ble.c` | UART转BLE |

### 7.2 BLE命令处理

```c
// 蓝牙数据转发
void wt_app_deal_bt_msg(void);

// 协议处理
Process_protocol_cmd(uart_trans_backpack_buf, buff-3, Send_WT_protocol_buf, rec_from);
```

---

## 8. 串口通信函数

### 8.1 串口配置

| 串口 | 用途 | 波特率 | RX引脚 | TX引脚 |
|------|------|--------|--------|--------|
| HS UART | 主控通信 | 115200 | PE3 | PF5 |
| UART1 | 语音芯片 | 115200 | PF3 | PF2 |
| BLE UART | 蓝牙模块 | - | - | - |

### 8.2 数据帧格式

```
帧格式: 7E [LEN] FF [TYPE] [CMD] [DATA...] [CRC] EF
       7E - 帧头
       LEN - 数据长度
       FF - 固定值
       TYPE - 类型 (WT_DISPLAY/WT_BLE/WT_SPEEDCH)
       CMD - 命令码
       DATA - 数据
       CRC - 校验和
       EF - 帧尾
```

### 8.3 关键命令码

| 命令码 | 功能 |
|--------|------|
| `WT_VER_INFO` | 获取版本信息 |
| `WT_MUSIC_INDEX_PLAY` | 播放指定音乐 |
| `WT_VIDEO_INDEX` | 播放动画 |
| `WT_TFT_BLK` | 屏幕背光控制 |
| `WT_UPDATE_DATA` | 升级数据 |
| `WT_UPDATE_INFO` | 升级信息 |
| `WT_SCREEN_CLEAR` | 清屏 |
| `WT_SET_PWM_DUTY` | PWM占空比设置 |

---

## 9. 示例代码

### 9.1 添加新功能

```c
// 1. 在 func.c 中添加功能入口
extern void func_my_demo(void);
extern compo_form_t *func_my_demo_form_create(void);

const func_t tbl_func_create[] = {
    {FUNC_MY_DEMO, func_my_demo_form_create},
};

const func_t tbl_func_entry[] = {
    {FUNC_MY_DEMO, func_my_demo},
};

// 2. 实现功能
void func_my_demo(void)
{
    // 功能实现
}

compo_form_t *func_my_demo_form_create(void)
{
    compo_form_t *frm = compo_form_create(true);
    // 创建UI组件
    return frm;
}
```

### 9.2 添加新串口命令

```c
// 在 wt_app_uart.c 的 app_wt_display_expand() 中添加
case WT_NEW_CMD:
    if(len != 2) result = 1;
    else {
        // 处理命令
        result = 0;
    }
    app_send_ask(WT_DISPLAY, buf[0], result, rec_from);
    break;
```

### 9.3 添加新引脚配置

```c
// 在 port_xxx.c 中添加
void port_xxx_init(void)
{
    // GPIO配置
    GPIOXDIR &= ~BIT(n);      // 输入
    GPIOXPU  |= BIT(n);       // 上拉
    GPIOXFEN |= BIT(n);       // 功能复用
}
```

---

## 附录: GPIO寄存器说明

| 寄存器 | 功能 |
|--------|------|
| GPIOAFEN | 功能选择使能 |
| GPIOADE | 模拟/数字选择 |
| GPIOADIR | 输入/输出方向 |
| GPIOASET/GPIOACLR | 输出设置/清除 |
| GPIOPU | 上拉使能 |
| GPIODE | 驱动能力 |

---

**文档版本**: 1.1
**更新日期**: 2025-09-08
