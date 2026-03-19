#include "include.h"

#define TRACE_EN                0

#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif

/**
 * -------------gui stack manage-----------------
    根据界面跳转的复杂程度是否入栈管理
 **/
typedef struct {
    u8 task_tbl[TASK_STACK_MAX];
    u8 num;
} task_stack_t;

static task_stack_t task_stack;

/**
 * @brief 堆栈初始化
 **/
void task_stack_init(void)
{
    task_stack.num = 0;
}

/**
 * @brief 入栈
          目前首先入栈的是时钟表盘
 * @param[in] val : 入栈的值
 **/
void task_stack_push(u8 val)
{
    printf("%s:[", __func__);
    for (u8 i = 0; i < task_stack.num; i++) {    //有重复值直接回退到第一次入栈处
        if (task_stack.task_tbl[i] == val) {
            task_stack.num = i + 1;
            printf("%d]<--[%d]\n", val, val);
            return;
        } else {
            printf("%d ", task_stack.task_tbl[i]);
        }
    }
    if (task_stack.num < TASK_STACK_MAX) {
        task_stack.task_tbl[task_stack.num] = val;
        task_stack.num++;
        printf("%d]<--[%d]\n", val, val);
    } else {
        printf("]<--[%d]\n", val, val);
    }
}

/**
 * @brief 出栈
 * @return 出栈后，处于栈顶的值
 **/
u8 task_stack_pop(void)
{
    printf("%s", __func__);
    TRACE(":[");
    u8 val = 0;
#if TRACE_EN
    if (task_stack.num > 0) {
        for (u8 i = 0; i < (task_stack.num - 1); i++) {
            if (i == task_stack.num - 2) {
                val = task_stack.task_tbl[i];
                TRACE("%d", val);
            } else {
                TRACE("%d ", task_stack.task_tbl[i]);
            }
        }
        task_stack.num--;
        TRACE("]-->[%d]\n", task_stack.task_tbl[task_stack.num]);
    } else {
	    TRACE("]-->[]\n");
	}
#else
    if (task_stack.num > 0) {
        task_stack.num--;
        if (task_stack.num) {
            val = task_stack.task_tbl[task_stack.num - 1];
        }
    }
    printf("[top:%d]\n", val);
#endif // TRACE_EN
    return val;
}

/**
 * @brief 获取栈顶
 * @return 栈顶的值
 **/
u8 task_stack_get_top(void)
{
    if (task_stack.num > 0) {
        return task_stack.task_tbl[task_stack.num - 1];
    }
    return 0;
}

/**
 * @brief 获取栈顶前一个任务值
 * @return 栈顶前一个任务值
 **/
u8 task_stack_get_last(void)
{
    if (task_stack.num > 1) {
        return task_stack.task_tbl[task_stack.num - 2];
    }
    return 0;
}
