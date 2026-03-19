/**************************************************
*@brief:
*      WT_BSP_SIMPLE_BLE
*@AUTHOR:
*      WT_C0(luozhulong)
*@time:
*      2025-03-22-09-55
**************************************************/


/*********************************************************
 * @brief:
 *       简单ble适配
 * @return:
 *       0/正数：正常    负数：失败
 ********************************************************/
#include "bsp_sble.h"

#if (USE_BSP_HARD_BLE == 1)
/******************************************************/
#include "app_ab_link.h"




#ifdef __cplusplus
extern "C" {
#endif

/*********************************************************************************************
 * @return[int] 0: 成功
                0x0C: APP没打开client_config，或发送的数据大于MTU，或BLE没连接
                0x57: 内部缓存已满
                0x56：发送数据为空指针；或发送数据大小超过init设置的(txpkt_init函数的buf_size参数)
**********************************************************************************************/
static char exchange_ble_send_err(unsigned char err)
{
    printf("ble err = %d", err);
    char ret = BSP_BLE_FAILED;
    switch(err){
        case 0X00:
        {
            ret = BSP_BLE_NO_ERROR;
        }
        break;
        case 0X0C:
        {
            ret = BSP_BLE_NO_WRITE_CCC;
        }
        break;
        case 0X57:
        {
            ret = BSP_BLE_BUFF_FULL;
        }
        break;
        default:;break;
    }
/***************************************** */
return ret;
}


unsigned char bsp_ble_power = 0;
char bsp_sample_ble_init(void (* user_callback)(unsigned char *buf, unsigned int len))
{
    bt_init();
    bt_setup();
    /***************************************** */
    return BSP_BLE_SUCCEED;
}

char bsp_sample_ble_exit()
{
    bt_off();
    /***************************************** */
    return BSP_BLE_SUCCEED;
}

unsigned char bsp_ble_adv_states = 1;
char bsp_sample_ble_adv_enable(unsigned char adv_enable)
{
    if(adv_enable){
        bsp_ble_adv_states = 1;
        ble_enable_adv();
    }else{
        bsp_ble_adv_states = 0;
        ble_disable_adv();
    }
    /******************************************/
    return BSP_BLE_SUCCEED;
}


char bsp_sample_get_ble_adv_states(unsigned char *adv_states)
{
    *adv_states = bsp_ble_adv_states;
    /******************************************/
    return BSP_BLE_SUCCEED;
}

char bsp_sample_get_ble_connect_states(unsigned char *connect_states)
{
    *connect_states = ble_is_connect();
    /******************************************/
    return BSP_BLE_SUCCEED;
}

char bsp_sample_ble_get_tx_valid_len(unsigned int *argc)
{

    /***************************************** */
    return BSP_BLE_FAILED;
}

char bsp_sample_ble_send_data(unsigned char *buf, unsigned int len)
{
    return  exchange_ble_send_err(ble_tx_notify(trans_gatts_tx_base.handle, buf, len));
    /***************************************** */
}

char bsp_sample_ble_get_status(unsigned char *argc)
{
    if(ble_is_connect()){
        if(ble_gatt_get_client_config(0X09) != 0){
            printf("has notify \n");
            *argc = BSP_BLE_ST_NOTIFY_IDICATE;
            return BSP_BLE_SUCCEED;
        }else{
            printf("no notify \n");
        }
    }else{
        *argc = BSP_BLE_ST_DISCONN;
        return BSP_BLE_SUCCEED;
    }
    /*****************************************  */
    *argc = BSP_BLE_ST_NULL;
    return BSP_BLE_FAILED;
}

char bsp_sample_ble_set_adv_data(unsigned char *buf, unsigned int len)
{
    extern u32 ble_app_set_adv_data(uint8_t *adv_data, uint8_t len);
    if(ble_app_set_adv_data(buf, len)){
        return BSP_BLE_SUCCEED;
    }else {
        return BSP_BLE_FAILED;
    }
    /***************************************** */
}

char bsp_sample_get_adv_data(unsigned char *buf, unsigned char *length)
{
    unsigned char buf_len = 32;
    extern u32 ble_get_adv_data(u8 *adv_buf, u32 buf_size);
    *length = ble_get_adv_data(buf, buf_len);
    /*****************************************************/
    return BSP_BLE_SUCCEED;
}

char bsp_sample_ble_set_service_uuid(unsigned char *uuid_buf, unsigned char length)
{
    param_set_service_uudid_addr(uuid_buf);  
}

char bsp_sample_ble_get_service_uuid(unsigned char *uuid_buf, unsigned char length)
{ 
    param_get_service_uudid_addr(uuid_buf);
}

char bsp_sample_ble_set_notify_uuid(unsigned char *uuid_buf, unsigned char length)
{ 
    param_set_notify_uudid_addr(uuid_buf);  
}

char bsp_sample_ble_get_notify_uuid(unsigned char *uuid_buf, unsigned char length)
{ 
    param_get_notify_uudid_addr(uuid_buf);  
}

char bsp_sample_ble_set_write_uuid(unsigned char *uuid_buf, unsigned char length)
{ 
    param_set_write_uudid_addr(uuid_buf);  
}

char bsp_sample_ble_get_write_uuid(unsigned char *uuid_buf, unsigned char length)
{ 
    param_get_write_uudid_addr(uuid_buf);  
}


char bsp_sample_ble_set_ble_name(unsigned char *name_buf, unsigned int len)
{

    extern bool ble_change_name(char *le_name);
    if(ble_change_name((char *)name_buf)){
        return BSP_BLE_SUCCEED;
    }else{
        return BSP_BLE_FAILED;
    }
    /***************************************** */
}

char bsp_sample_ble_get_ble_name(void *name_buf,unsigned char *len)
{
    *len = strlen(xcfg_cb.le_name);
    memcpy(name_buf, xcfg_cb.le_name, *len);
    /***************************************** */
    return BSP_BLE_SUCCEED;
}

//NULL
char bsp_sample_ble_set_addr(void *addr)
{
    memset(xcfg_cb.bt_addr, 0, 6);
    memcpy(xcfg_cb.bt_addr, addr, 6);
    return BSP_BLE_SUCCEED;
}


char bsp_sample_ble_get_ble_addr(unsigned char *addr)
{
    ble_get_local_bd_addr(addr);
    /***************************************** */
    return BSP_BLE_SUCCEED;
}

char bsp_sample_ble_disconnect()
{
    ble_disconnect();
    /***************************************** */
    return BSP_BLE_SUCCEED;
}



unsigned short bsp_ble_adv_inertval  = 0x60;
char bsp_sample_ble_set_adv_interval(unsigned short interval)
{
    bsp_ble_adv_inertval = interval;
    if((interval<= 32) || (interval >= 16384)) return BSP_BLE_FAILED;
    ble_set_adv_interval(bsp_ble_adv_inertval);
    /***************************************** */
    return BSP_BLE_SUCCEED;
}

char bsp_sample_ble_get_adv_interval(unsigned short *user_interval)
{

    *user_interval = bsp_ble_adv_inertval;
    /******************************************/
    return BSP_BLE_SUCCEED;
}

char bsp_sample_ble_set_adv_type(unsigned char type,unsigned char *peer_info)
{
    return BSP_BLE_FAILED;
}

char bsp_sample_ble_get_adv_type(unsigned char *user_adv_type)
{
    return BSP_BLE_FAILED;
}

 /************************************************************************************
 * @brief 修改rf发射功率
 * @param[in] txpwr: 发射功率
   注: txpwr最大值和默认值为7, 每减1, 功率大约降低3dbm, 实际功率值需做传导测试;
   此处调整为功率数字增益dig_gain, 可读取rfphy_tx_pwr(), 获取当前硬件配置的增益值;
 *************************************************************************************/
char bsp_sample_ble_set_tx_power(unsigned char tx_power)
{
    rfphy_tx_pwr(tx_power);
    return BSP_BLE_SUCCEED;
}

char bsp_sample_ble_get_tx_power(unsigned char *user_tx_power)
{
    unsigned int rf_power;
    //rf_power = bt_get_rfparm();
    return BSP_BLE_FAILED;
}

char bsp_sample_ble_request_change_MTU(unsigned short mtu)
{
    if(mtu > 522) return BSP_BLE_FAILED;
    extern u16 g_user_mtu;
    g_user_mtu = mtu;
    ble_exchange_mtu_request();
    /***************************************** */
    return BSP_BLE_SUCCEED;
}

char bsp_sample_ble_get_MTU(unsigned short *mtu)
{

    *mtu = ble_get_gatt_mtu();
    /***************************************** */
    return BSP_BLE_SUCCEED;
}


char bsp_sample_ble_clear_pair_msg()
{
    return BSP_BLE_FAILED;
}


char bsp_sample_ble_get_rssi(char *user_rssi)
{
    bt_read_conn_rssi();
    return BSP_BLE_FAILED;
}

#endif //USE_BSP_HARD_BLE


#ifdef __cplusplus
}
#endif



