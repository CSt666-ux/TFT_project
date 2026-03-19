#ifndef _WT_HUB_UPDATE_H_
#define _WT_HUB_UPDATE_H_
#include "include.h"

#define SINGLE_DATA_LEN (512)     //每次传输512个字节
#define WRITE_FLASH_LEN (1024)    //每次收足1024个字节写入flash

typedef struct{
    bool is_update;//是否开始升级
    bool update_finish;//升级是否完成
    bool w_flash;//是否开始写入flash
    bool ui_update_flag;//是否更新ui
    bool update_err;//升级是否出错
    bool ui_code_update_init;//代码升级的时候需要先初始化OTA接口
    int update_pack_size;//升级包的大小
    u32 ui_rec_len;//本次更新UI数据的总大小--BIN文件带有UI信息是会用到此变量
    u32 rec_size;//已经接收到数据个数--BIN文件带有UI信息是会用到此变量
    u16 ui_remain_num;//记录还未写入flash的UI数据个数--BIN文件带有UI信息是会用到此变量
    u8 ui_remain_buff[512];//存放还未写入的UI数据--BIN文件带有UI信息是会用到此变量
    u8 rec_data_buff[1024];//存放接收到的BIN文件的数据--1K数据
    u16 block_len;//已经接收到但还未写入的数据包的长度
    u8 block_step;//每包数据512个字节，接收到两包
    u8 process_step;//更新时的步骤

    u16 update_data_sep;//升级时的包序号
    u8 update_code_ui;//更新程序还是UI
    u8 ui_update_index;//要更新的表情包索引
    u32 ui_update_addr;
}HUB_UPDATE_INFO;

extern HUB_UPDATE_INFO u_info;

u8 hub_update_deal(u8* data_buff,u16 len);
u8 hub_update_pack_size(u32* _size);


u8 hub_update_process(u8* buff,u16 len);
u8 hub_get_update_status(void);
u8 hub_update_date_sep(u16 cur_sep);
u8 hub_update_ui_code_info(u8* buff,u16 len);
u8 hub_update_ui_code(u8* buff,u16 len);
u8 hub_update_rec_finish(void);
void hub_update_fail(void);
void hub_update_code_finish_done(void);









//typedef enum{
//    UPDATE_NONE             = 0,
//    UPDATE_CODE             = 1,
//    UPDATE_SINGLE_UI        = 2,
//    UPDATE_CODE_UI          = 3,
//    UPDATE_TOTAL_UI         = 4,
//    UPDATE_TYPE_MAX            ,
//}UPDATE_TYPE;
//
//typedef enum{
//    UPDATE_IDLE             = 0,
//    UPDATE_ING              = 1,
//    UPDATE_FINISH           = 2,
//}UPDATE_STATUS;
//
//typedef enum{
//    UPDATE_INFO             = 0,
//    UPDATE_WRITE            = 1,
//    UPDATE_DONE             = 2,
//    UPDATE_MAX                 ,
//}UPDATE_PROCESS;
//
//typedef enum{
//    U_NORMAL                = 0,
//    U_TYPE_ERR              = 1,
//    U_SIZE_ERR              = 2,
//    U_INDEX_ERR             = 3,
//    U_TIME_OUT_ERR          = 4,
//    U_PACK_NUM_ERR          = 5,
//}UPDATE_ERR_CODE;
//
//
//typedef struct{
//    u8  status;         //升级的状态，0未开始升级 1升级中 2升级完成
//    u8  type;           //升级的类型，1代码升级 2单个UI升级 3全部UI升级 4代码+全部UI升级
//    u8  flag;           //将接收到的数据写入flash
//    u8  process;        //升级流程
//    u8  step;           //要接收几次才能写入flash (WRITE_FLASH_LEN/SINGLE_DATA_LEN)
//    u8* data;           //存储接收的数据
//    u8* remain;         //存储剩余不足写入flash的数据（代码+全部UI升级时才会用到）
//    u8* data_prt;       //记录data记录到哪个位置
//    u8* remain_prt;     //记录remain记录到那个位置
//    u16 pack_num;       //包序号
//    u16 index;          //升级表情包时，指定升级哪个表情包
//    u32 addr;           //升级擦写FLASH时的起始地址
//    u32 t_size;         //整个升级包的大小
//    u32 r_size;         //已接收到的升级包的大小
//}HUB_UPDATE_T;
//
//u8   hub_update_process(u8* buff,u16 len);
//u8   hub_update_get_status(void);
//u8   hub_update_finish_done(void);



#endif//_WT_HUB_UPDATE_H_
