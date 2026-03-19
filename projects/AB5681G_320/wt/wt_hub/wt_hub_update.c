#include"wt_hub_update.h"
#include"wt_bsp_update.h"
#include"wt_pic_list.h"
#define HUB_UPDATE_LOG_EN    1
#if HUB_UPDATE_LOG_EN
#define HUB_UPDATE_LOG(x,...)      printf("[WT_HUB_UPDATE]"x"\n",##__VA_ARGS__)
#else
#define HUB_UPDATE_LOG(...)
#endif
static const u8 ui_update_head[8] = {0x44, 0x55, 0x46, 0x2D, 0x55, 0x49, 0x41, 0x42};//UI升级标志头

HUB_UPDATE_INFO u_info=
{
    .ui_code_update_init=0,//代码升级的时候需要先初始化OTA接口
    .update_pack_size = 0,//BIN文件总大小
    .ui_update_flag=0,//是否更新ui
    .ui_rec_len=0,//本次更新UI数据的总大小--BIN文件带有UI信息是会用到此变量
    .rec_size=0,//已经接收到数据个数--BIN文件带有UI信息是会用到此变量
    .ui_remain_num=0,//记录还未写入flash的UI数据个数--BIN文件带有UI信息是会用到此变量
    .ui_remain_buff={0},//存放还未写入的UI数据--BIN文件带有UI信息是会用到此变量
    .rec_data_buff={0},//存放接收到的BIN文件的数据
    .block_len=0,//已经接收到但还未写入的数据包的长度
    .block_step=0,//每包数据512个字节，接收到两包
    .process_step=0,//更新时的步骤
    .w_flash=0,//是否开始写入flash
    .update_data_sep=0,
    .update_code_ui=0,//升级UI还是程序
    .ui_update_index = 0,//需要升级的表情包索引
    .ui_update_addr = 0,//需要升级的表情包的flash地址
    .update_finish = 0,
};
static void clear_u_info(void)
{
    u8 temp = u_info.update_code_ui;
    memset(&u_info,0,sizeof(HUB_UPDATE_INFO));
    u_info.update_code_ui = temp;
}
static void ui_code_write(u8* buff, u16 len)
{
    if(u_info.ui_remain_num)
    {
        if((len+u_info.ui_remain_num) >= 512)
        {
            memcpy(&u_info.ui_remain_buff[u_info.ui_remain_num],buff,512-u_info.ui_remain_num);
            bsp_code_write(u_info.ui_remain_buff,512);
            len -= (512-u_info.ui_remain_num);
            buff += (512-u_info.ui_remain_num);
            u_info.ui_remain_num = 0;
        }
        else
        {
            memcpy(&u_info.ui_remain_buff[u_info.ui_remain_num],buff,len);
            u_info.ui_remain_num += len;
            len = 0;
            return;
        }
    }
    while(len >= 512)
    {
        bsp_code_write(buff,512);
        buff += 512;
        len -= 512;
    }
    if(len)
    {
        memcpy(u_info.ui_remain_buff,buff,len);
        u_info.ui_remain_num = len;
    }
}
static void ui_write(u8* ui_buff,u16 len)
{
    if(u_info.ui_remain_num)
    {
        if(len+u_info.ui_remain_num > 512)
        {
            memcpy(&u_info.ui_remain_buff[u_info.ui_remain_num],ui_buff,512-u_info.ui_remain_num);
            bsp_ui_write(u_info.ui_remain_buff);
            len -= (512-u_info.ui_remain_num);
            ui_buff += (512-u_info.ui_remain_num);
            u_info.ui_remain_num = 0;
        }
        else
        {
            memcpy(&u_info.ui_remain_buff[u_info.ui_remain_num],ui_buff,len);
            u_info.ui_remain_num += len;
            HUB_UPDATE_LOG("u_info.ui_remain_num:%d",u_info.ui_remain_num);
            len = 0;
            return;
        }
    }
    while(len >= 512)
    {
        bsp_ui_write(ui_buff);
        ui_buff += 512;
        len -= 512;
    }
    if(len)
    {
        memcpy(u_info.ui_remain_buff,ui_buff,len);
        u_info.ui_remain_num = len;
    }
}
u8 hub_update_process(u8* buff,u16 len)
{
    if(u_info.update_code_ui == 3)
    {
        return hub_update_deal(buff,len);
    }
    else
    {
        return hub_update_ui_code(buff,len);
    }
}
u8 hub_update_deal(u8* data_buff,u16 len)
{
    if(!u_info.is_update) return 1;
    u8* buff_ptr = u_info.rec_data_buff;
    u8 block_threshold = (u_info.update_pack_size > SINGLE_DATA_LEN) ? 2 : 1;  // 动态设置块阈值
    HUB_UPDATE_LOG("CUR REC LEN %d",len);
    //每次接收512个字节,接收两次数据后将写flash标志位置1
    if(u_info.block_step!= block_threshold)
    {
        u_info.block_len += len;
        memcpy((u_info.rec_data_buff+u_info.block_step*SINGLE_DATA_LEN),data_buff,len);
        u_info.block_step++;
        if(block_threshold ==  u_info.block_step)
        {

            u_info.update_pack_size = u_info.update_pack_size < 512 ? 0 : (u_info.update_pack_size-u_info.block_len);//升级包大小减掉已经接收到的数据个数
            HUB_UPDATE_LOG("u_info.update_pack_size:%d",u_info.update_pack_size);
            u_info.w_flash = 1;
            u_info.block_step = 0;
        }
    }


    if(u_info.w_flash)
    {
        u_info.w_flash = 0;//清除写flash标志位
        if(u_info.process_step == 0)
        {
            bsp_update_init_wt();
//          print_r(u_info.rec_data_buff,8);
            if(memcmp(ui_update_head,u_info.rec_data_buff,8)==0)//检查BIN文件是否带有UI数据
            {
                u_info.process_step = 1;
                u8 i = 0;
                for(i = 8; i<23 ; i++)
                {
                    if(u_info.rec_data_buff[i]==0x0D) break;
                    u_info.ui_rec_len =  (u_info.ui_rec_len*10 + (u_info.rec_data_buff[i] - '0'));
                }
                buff_ptr += (i+2);
                u_info.block_len -= (i+2);
            }
            else
            {
                bsp_pack_info_read();
                u_info.process_step = 2;
            }
        }
        if(u_info.process_step == 1)//BIN文件带有UI信息
        {
            HUB_UPDATE_LOG("u_info.rec_size :%d\n",u_info.rec_size);
            HUB_UPDATE_LOG("u_info.block_len :%d\n",u_info.block_len);
            HUB_UPDATE_LOG("u_info.ui_rec_len:%d\n",u_info.ui_rec_len);
            HUB_UPDATE_LOG("u_info.ui_remain_num :%d\n",u_info.ui_remain_num);
            if((u_info.rec_size + u_info.block_len)<= u_info.ui_rec_len)
            {
                ui_write(buff_ptr,u_info.block_len);
            }
            else
            {
                if(u_info.rec_size < u_info.ui_rec_len)
                {
                    ui_write(buff_ptr,u_info.ui_rec_len-u_info.rec_size);
                    if(u_info.ui_remain_num)
                    {
                        bsp_ui_write(u_info.ui_remain_buff);
                        u_info.ui_remain_num = 0;
                    }
                    bsp_pack_info_read();
                    ui_code_write(u_info.rec_data_buff+(u_info.ui_rec_len-u_info.rec_size),u_info.block_len-(u_info.ui_rec_len-u_info.rec_size));
                }
                else
                {
                    ui_code_write(u_info.rec_data_buff,u_info.block_len);
                }
            }
            u_info.rec_size += u_info.block_len;
            u_info.block_len = 0;
        }
        else if(u_info.process_step == 2)//BIN文件只有代码信息
        {
            bsp_code_write(u_info.rec_data_buff,u_info.block_len);
            u_info.block_len = 0;
        }
    }
    if(u_info.update_pack_size == 0)
    {
        return 0xff;
//      bsp_update_pack_rec_finish();
    }
    return 0;
}

u8 hub_update_pack_size(u32* _size)
{
    if(u_info.is_update) return 1;
    u_info.is_update = 1;
    u_info.update_pack_size = *_size;
    HUB_UPDATE_LOG("update_pack_size:%d", u_info.update_pack_size);
    return 0;
}

u8 hub_update_ui_code(u8* buff,u16 len)
{
    u8 result = 0;
    if(u_info.is_update == 0) return 1;
    //HUB_UPDATE_LOG("u_info.update_pack_size:%d ",u_info.update_pack_size);
    u8 block_threshold = (u_info.update_pack_size > SINGLE_DATA_LEN) ? 2 : 1;
    //HUB_UPDATE_LOG("block_threshold:%d",block_threshold);
    //HUB_UPDATE_LOG("u_info.block_step:%d",u_info.block_step);
    if(u_info.block_step!= block_threshold)
    {
        //HUB_UPDATE_LOG("cur_rec_len:%d",len);
        u_info.block_len += len;
        memcpy((u_info.rec_data_buff+u_info.block_step*SINGLE_DATA_LEN),buff,len);
        u_info.block_step++;
        if(block_threshold == u_info.block_step)
        {
            u_info.update_pack_size = u_info.update_pack_size < 512 ? 0 : (u_info.update_pack_size-u_info.block_len);//升级包大小减掉已经接收到的数据个数
            if(u_info.update_pack_size < 0) u_info.update_pack_size = 0;
            //HUB_UPDATE_LOG("u_info.update_pack_size:%d",u_info.update_pack_size);
            u_info.w_flash = 1;
            u_info.block_step = 0;
            //HUB_UPDATE_LOG("--------------------------");
            //print_r(u_info.rec_data_buff,u_info.block_len);
            //HUB_UPDATE_LOG("**************************");
        }
    }
    if(u_info.w_flash)
    {
        u_info.w_flash = 0;

        if(u_info.update_code_ui == 1)//升级程序
        {
            if(u_info.ui_code_update_init == 0)
            {
                u_info.ui_code_update_init = 1;
                bsp_update_init_wt();
                bsp_pack_info_read();
            }
            bsp_code_write(u_info.rec_data_buff,u_info.block_len);
            u_info.block_len = 0 ;
        }
        else//升级单个UI
        {
            u8* prt = u_info.rec_data_buff;
            wt_ui_err[u_info.ui_update_index] = 0;
            /*----------------------------
            这里还没有做检测bin文件是否是符合ui头
            //-----------------------------*/
             while(u_info.block_len >=512)
            {
                bsp_ui_index_write(prt,u_info.ui_update_addr);
                u_info.block_len -= 512;
                prt+=512;
                u_info.ui_update_addr+=512;
                //HUB_UPDATE_LOG("UI_ADDR:%x",u_info.ui_update_addr);
                //HUB_UPDATE_LOG("u_info.block_len2---:%d",u_info.block_len);
            }
            if(u_info.block_len!=0)
            {
                HUB_UPDATE_LOG("u_info.block_len3---:%d",u_info.block_len);
                u_info.block_len=0;
                bsp_ui_index_write(prt,u_info.ui_update_addr);
            }
        }
    }
    if(u_info.update_pack_size == 0)
    {
        if(u_info.update_code_ui == 1)
        {
            result = 0xff;
//            bsp_update_pack_rec_finish();
            /*----------------------------
            代码升级部分升级完按原本流程应该是直接解压，
            但是考虑到交互的原因另写了一个函数，交互完成后
            调用解压
            -------------------------------*/
        }
        else
        {
            result = 0xfe;
            wt_ui_err[u_info.ui_update_index] = 1;
        }

        u_info.is_update = 0;
        clear_u_info();
        HUB_UPDATE_LOG("update finish");
        return result;
    }
    return 0;
}
u8 hub_update_ui_code_info(u8* buff,u16 len)
{
    if(u_info.is_update) return 1;
    u32 ui_addr = 0;
    u32 ui_size = 0;
    u32 data_size = 0;
    u16 index = buff[1]<<8|buff[2];
    if(buff[0]>0||buff[0]<5)
    {
        u_info.update_code_ui =  buff[0];
    }
    else
    {
        return 1;
    }
    if(index == 0 && u_info.update_code_ui == 2) return 1;
    data_size = ((buff[3]<<24) | (buff[4]<<16) | (buff[5]<<8) | buff[6]);
    HUB_UPDATE_LOG("data_size %d",data_size);

    if((u_info.update_code_ui == 1)&&(data_size>UPDATA_PACK_SIZE))
    {
        return 1;
    }
    else if(u_info.update_code_ui == 2)
    {
        u_info.ui_update_index = index-1;
        if(u_info.ui_update_index >= ui_total)
        {
            return 1;
        }
        os_spiflash_read(&ui_size,UI_SIZE_INFO+4*(index-1),4);
        if(data_size>ui_size)
        {
            return 1;
        }
        os_spiflash_read(&ui_addr,UI_ADDR_INFO+4*(index-1),4);
        u_info.ui_update_addr = ui_addr;
    }
    else if(u_info.update_code_ui == 3)
    {
        hub_update_pack_size(&data_size);
    }
    else if(u_info.update_code_ui == 4)
    {
        if(data_size>UI_SIZE_MAX) return 1;
        u_info.ui_update_addr = UI_NUM_INFO;
    }
    u_info.update_pack_size = data_size;


    u_info.is_update = 1;
    HUB_UPDATE_LOG("u_info.update_code_ui:%d",u_info.update_code_ui);
    HUB_UPDATE_LOG("u_info.ui_update_index:%d",u_info.ui_update_index);
    HUB_UPDATE_LOG("u_info.update_pack_size:%d",u_info.update_pack_size);
    HUB_UPDATE_LOG("u_info.ui_update_addr:0x%x",u_info.ui_update_addr);
    return 0;


}
u8 hub_update_date_sep(u16 cur_sep)
{
    HUB_UPDATE_LOG("CUR_SEP:%d  u_info.update_data_sep:%d",cur_sep,u_info.update_data_sep);
    if(u_info.is_update==0) return 1;
    if(cur_sep == u_info.update_data_sep)
    {
        u_info.update_data_sep ++;
        return 0;
    }
    else
    {
        clear_u_info();
        return 1;
    }
}
u8 hub_update_rec_finish(void)
{
    if(u_info.update_finish)
    {
        u_info.update_finish = 0;
        return 0;
    }
    return 1;
}
void hub_update_code_finish_done(void)
{
    bsp_update_pack_rec_finish();
}
u8 hub_get_update_status(void)
{
    return u_info.is_update;
}
void hub_update_fail(void)
{
    clear_u_info();
}





//u8 data[4096]   AT(.disp.update_wt);
//u8 remain[4096] AT(.disp.update_wt);
//
//HUB_UPDATE_T update_t;
//static u8 chang_wt_err_list(u8 type,u16 index,u8 status)
//{
//    if(type>2)                      return 1;
//    if(type == 1 && index>=UI_MAX)  return 1;
//    if(type == 0)                   memset(wt_ui_err,status,UI_MAX);
//    if(type == 1)                   wt_ui_err[index] = status;
//
//    os_spiflash_erase(FLASH_SECTOR1_ADDR);
//    os_spiflash_program(wt_ui_err,FLASH_SECTOR1_ADDR,UI_MAX);
//    return 0;
//}
//static u8 update_code(u8* data,u16 len)
//{
//
//}
//static u8 update_ui(u8* data,u16 len)
//{
//
//}
//static u8 update_total(u8* data,u16 len)
//{
//
//}
//static u8 update_info(u8* data,u16 len)
//{
//    u32 size_temp  = data[3]<<24|data[4]<<16|data[5]<<8|data[6];
//    u16 index_temp = data[1]<<8|data[2];
//    HUB_UPDATE_LOG("size_temp %d index_temp %d",size_temp,index_temp);
//    switch(data[0])
//    {
//        case UPDATE_CODE:
//            if(size_temp>CODE_SIZE_MAX)                 return U_SIZE_ERR;
//            update_t.type    = data[0];
//            update_t.addr    = CODE_ADDR_INFO;
//            update_t.t_size  = size_temp;
//            update_t.status  = UPDATE_ING;
//            break;
//        case UPDATE_SINGLE_UI:
//            if(index_temp > ui_total)                   return U_INDEX_ERR;
//            if(size_temp  > get_ui_size(index_temp-1))  return U_SIZE_ERR;
//            update_t.type    = data[0];
//            update_t.addr    = get_ui_addr(index_temp-1);
//            update_t.t_size  = size_temp;
//            update_t.status  = UPDATE_ING;
//            break;
//        case UPDATE_CODE_UI:
//            if(size_temp>CODE_UI_TOTAL)                 return U_SIZE_ERR;
//            update_t.type    = data[0];
//            update_t.t_size  = size_temp;
//            update_t.status  = UPDATE_ING;
//            break;
//        case UPDATE_TOTAL_UI:
//            if(size_temp>UI_SIZE_MAX)                   return U_SIZE_ERR;
//            update_t.type    = data[0];
//            update_t.addr    = UI_NUM_INFO;
//            update_t.t_size  = size_temp;
//            update_t.status  = UPDATE_ING;
//            break;
//        default:
//            return U_TYPE_ERR;
//            break;
//    }
//    return U_NORMAL;
//}
//
//
//static u8 update_write(u8* data,u16 len)
//{
//    u8 result = 0;
//
//    if  (update_t.pack_num != (data[0]<<8|data[1])) return U_PACK_NUM_ERR;
//    else update_t.pack_num++;
//
//    if(update_t.step == 0)
//    {
//        if(update_t.t_size > WRITE_FLASH_LEN)
//        {
//            update_t.step = WRITE_FLASH_LEN / SINGLE_DATA_LEN;
//        }
//        else
//        {
//            update_t.step = (update_t.t_size % SINGLE_DATA_LEN) == 0 ?
//                            (update_t.t_size/SINGLE_DATA_LEN):
//                            ((update_t.t_size/SINGLE_DATA_LEN) + 1);
//        }
//    }
//
//    if(update_t.step != 0)
//    {
//        memcpy(update_t.data_prt,data,len);
//        update_t.data_prt += len;
//        update_t.step     -= 1;
//        if(update_t.step == 0)
//        {
//            update_t.flag   = 1;
//            update_t.t_size = update_t.t_size > WRITE_FLASH_LEN ?
//                              (update_t.t_size - WRITE_FLASH_LEN) : 0;
//        }
//    }
//
//    if(update_t.flag)
//    {
//        update_t.flag = 0;
//        switch(update_t.type)
//        {
//            case UPDATE_CODE:
//                break;
//            case UPDATE_SINGLE_UI:
//            case UPDATE_TOTAL_UI:
//                break;
//            case UPDATE_CODE_UI:
//                break;
//            default:
//                break;
//        }
//    }
//    return result;
//}
//
//u8 hub_update_process_(u8* data,u16 len)
//{
//    u8 result = U_NORMAL;
//    switch(update_t.process)
//    {
//        case  UPDATE_INFO:
//            result = update_info(data,len);
//            if(result == U_NORMAL) update_t.process = UPDATE_ING;
//            break;
//        case  UPDATE_ING:
//
//            break;
//        case  UPDATE_FINISH:
//
//            break;
//        default:
//            break;
//    }
//    return  result;
//}
