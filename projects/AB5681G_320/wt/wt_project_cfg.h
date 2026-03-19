#ifndef WT_PROJECT_CFG_H
#define WT_PROJECT_CFG_H

///工程级别宏定义 若单一工程可直接在"wt_define_cfg.h"中定义即可

/*
1.4M容量可支持的版本
    版本A:EDR+录音（ 要关闭调试 CONFIG_DEBUG_ENABLE）
    版本B:BLE+    （ 支持调试log信息输出，关闭log信息输出可以支持录音功能）
2.8M容量可支持的版本
    版本A:BLE+EDR+录音   （支持调试log信息输出）

*/

#define USE_BSP_HARD_BLE              1
#define USE_2801_BPS_BLE_PATCH        1

#define USE_BSP_HARD_UART             1
#define USE_2801_BPS_UART_PATCH       1


#define TCFG_SOFT_CHECK_CAL_PROTOCOL  1
#define TCFG_SOFT_ANALYZE_PROTOCOL    1






#endif
