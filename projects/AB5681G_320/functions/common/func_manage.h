#ifndef _FUNC_MANAGE_H
#define _FUNC_MANAGE_H

#define TASK_STACK_MAX                      8         //任务堆栈最大入栈个数


///----------------------任务堆栈----------------------
/**
 * @brief 堆栈初始化
 **/
void task_stack_init(void);

/**
 * @brief 入栈
          目前首先入栈的是时钟表盘
 * @param[in] val : 入栈的值
 **/
void task_stack_push(u8 val);

/**
 * @brief 出栈
 * @return 出栈后，处于栈顶的值
 **/
u8 task_stack_pop(void);

/**
 * @brief 获取栈顶
 * @return 栈顶的值
 **/
u8 task_stack_get_top(void);

/**
 * @brief 获取栈顶前一个任务值
 * @return 栈顶前一个任务值
 **/
u8 task_stack_get_last(void);

#endif
