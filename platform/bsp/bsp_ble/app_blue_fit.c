#include "include.h"
#include "app_ab_link.h"

#include "wt_hub_cbuf.h"

#if SECURITY_PAY_EN
#include "alipay_bind.h"
#endif

#if 1//(USE_APP_TYPE == USE_AB_APP)

///////////////////////////////////////////////////////////////////////////
#define AB_MATE_VID     2           //广播包协议版本号
#define AB_MATE_BID     0x000000    //代理商和客户ID，0表示原厂bluetrum
#define ADV_VID_POS     (4 + 3)
#define ADV_MAC_POS     (7 + 3)
#define ADV_FMASK_POS   (13 + 3)
#define ADV_BID_POS     (14 + 3)

#define BLE_MAX_LOCAL_NAME 32

#define IMAGE_SIZE      1024

uint8_t adv_data_const[] = {
    // Flags general discoverable, BR/EDR not supported
    0x02, 0x01, 0x06,

    // Manufacturer Specific Data
    //len type  CID        VID   PID        MAC                            FMASK  BID
    //0x10, 0xff, 0x42,0x06, AB_MATE_VID, 0x02,0x00, 0x00,0x00,0x00,0x00,0x00,0x00, 0x00,  0x00,0x00,0x00,
};

const uint8_t scan_data_const_name[] = {
    // Complete Local Name
    0x0A, 0x09, 'B','T','5','6','8','0','-','B','L','E',
};

const uint8_t scan_data_const[] = {
    0x09, 0x16, 0x02, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

u32 ble_get_scan_data(u8 *scan_buf, u32 buf_size)
{
    u8 ble_addr[6];
    memset(scan_buf, 0, buf_size);
    u32 data_len = sizeof(scan_data_const_name);
    memcpy(scan_buf, scan_data_const_name, data_len);

    //读取BLE配置的蓝牙名称
    int len_name;
    len_name = strlen(xcfg_cb.le_name);

    if (len_name > 0) {
        memcpy(&scan_buf[2], xcfg_cb.le_name, len_name);
        data_len = 2 + len_name;
        scan_buf[0] = len_name + 1;
    }

    memcpy(&scan_buf[data_len], scan_data_const, sizeof(scan_data_const));
    data_len += sizeof(scan_data_const);

    ble_get_local_bd_addr(ble_addr);
	memcpy(scan_buf + data_len - 6, ble_addr, 6);

    printf("--->scan_buf:");
    print_r(scan_buf, data_len);

    return data_len;
}

bool ble_change_name(char *le_name)
{
    char name_cache[32] = {0};
    uint8_t scan_data_len = 0;
    uint8_t scan_data[31] = {0};
    memcpy(name_cache, xcfg_cb.le_name, sizeof(xcfg_cb.le_name));
    memset(xcfg_cb.le_name, 0, sizeof(xcfg_cb.le_name));
    memcpy(xcfg_cb.le_name, le_name, strlen(le_name));
    scan_data_len = ble_get_scan_data(scan_data, 31);
    bool ret = ble_set_scan_rsp_data((uint8_t*)scan_data, scan_data_len);
    if (!ret) {
        printf("scan data over length!\n");
        memcpy(xcfg_cb.le_name, name_cache, sizeof(name_cache));
    }
    return ret;
}

u32 ble_app_set_adv_data(uint8_t *adv_data, uint8_t len)
{
    memcpy(adv_data_const, adv_data, len);
    return ble_set_adv_data((uint8_t*)adv_data_const, len);
}


u32 ble_get_adv_data(u8 *adv_buf, u32 buf_size)
{
    printf("%s\n", __func__);
    //u8 edr_addr[6];
    u32 data_len = sizeof(adv_data_const);
    //u32 bid = AB_MATE_BID;

    memset(adv_buf, 0, buf_size);

    // get adv const
    memcpy(adv_buf, adv_data_const, data_len);

    // // get mac addr
    // ble_get_local_bd_addr(edr_addr);

    // //广播包协议从版本1之后，经典蓝牙地址都做个简单的加密操作，不直接暴露地址
    // if(AB_MATE_VID > 1){
    //     for(u8 i = 0; i < 6; i++){
    //         edr_addr[i] ^= 0xAD;
    //     }
    // }

    // memcpy(&adv_buf[ADV_MAC_POS], edr_addr, 6);
    // memcpy(&adv_buf[ADV_BID_POS], &bid, 3);

    printf("--->adv_buf:");
    print_r(adv_buf, data_len);

    return data_len;
}

/***
*   ble tx buf set
*/
#define MAX_NOTIFY_NUM              4
#if SECURITY_PAY_EN
    #define MAX_NOTIFY_LEN          110     //max=247
#else
    #define MAX_NOTIFY_LEN          247     //max=247
#endif // SECURITY_PAY_EN
#define NOTIFY_POOL_SIZE            (MAX_NOTIFY_LEN + sizeof(struct txbuf_tag)) * MAX_NOTIFY_NUM

AT(.ble_cache.att)
uint8_t notify_tx_pool[NOTIFY_POOL_SIZE];

void ble_txpkt_init(void)
{
    txpkt_init(&notify_tx, notify_tx_pool, MAX_NOTIFY_NUM, MAX_NOTIFY_LEN);
    notify_tx.send_kick = ble_send_kick;
}

/***
*   ble rx buf set
***/
//#define BLE_CMD_BUF_LEN     8
//#define BLE_CMD_BUF_MASK    (BLE_CMD_BUF_LEN - 1)
//
//#if SECURITY_PAY_EN
//	#define BLE_RX_BUF_LEN      110
//#else
//	#define BLE_RX_BUF_LEN      64
//#endif // SECURITY_PAY_EN

//struct ble_cmd_t{
//    u8 len;
//    u16 handle;
//    u8 buf[BLE_RX_BUF_LEN];
//};
//
//static struct ble_cmd_cb_t {
//    struct ble_cmd_t cmd[BLE_CMD_BUF_LEN];
//    u8 cmd_rptr;
//    u8 cmd_wptr;
//    bool wakeup;
//} ble_cmd_cb AT(.ble_cache.cmd);

//--------------------------------------------------------
//app protocol
static const uint8_t uart_service_primay_uuid128[16]={0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x00,0xE0,0x00,0x00};
const uint8_t tx_uuid128[16]={0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x01,0xE0,0x00,0x00};
const uint8_t rx_uuid128[16]={0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x02,0xE0,0x00,0x00};
//const uint8_t image_uuid128[16]={0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x03,0xE0,0x00,0x00};


unsigned char trans_uuid[6] = {0xF0,0x00,0xF0,0x01,0xF0,0x02};
uint8_t uart_trans_service_primay_uuid128[16]={0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x00,0xF0,0x00,0x00};
uint8_t uart_trans_tx_uuid128[16]={0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x01,0xF0,0x00,0x00};
uint8_t uart_trans_rx_uuid128[16]={0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0X02,0xF0,0x00,0x00};

// uint8_t define_service_primay_uuid128[16]={0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x00,0xF1,0x00,0x00};
// uint8_t define_tx_uuid128[16]={0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x01,0xF1,0x00,0x00};
// uint8_t define_rx_uuid128[16]={0xFB,0x34,0x9B,0x5F,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x02,0xF1,0x00,0x00};



static const gatts_uuid_base_st uuid_tx_primay_base = {
    .type = BLE_GATTS_UUID_TYPE_128BIT,
    .uuid = uart_service_primay_uuid128,
};

static const gatts_uuid_base_st gatt_tx_base = {
    .props = ATT_NOTIFY,
    .type = BLE_GATTS_UUID_TYPE_128BIT,
    .uuid = tx_uuid128,
};

static const gatts_uuid_base_st gatt_rx_base = {
    .props = ATT_WRITE_WITHOUT_RESPONSE,
    .type = BLE_GATTS_UUID_TYPE_128BIT,
    .uuid = rx_uuid128,
};

static const gatts_uuid_base_st uuid_tx_trans_primay_base = {
    .type = BLE_GATTS_UUID_TYPE_128BIT,
    .uuid = uart_trans_service_primay_uuid128,
};

static const gatts_uuid_base_st gatt_trans_tx_base = {
    .props = ATT_NOTIFY,
    .type = BLE_GATTS_UUID_TYPE_128BIT,
    .uuid = uart_trans_tx_uuid128,
};

static const gatts_uuid_base_st gatt_trans_rx_base = {
    .props = ATT_WRITE_WITHOUT_RESPONSE,
    .type = BLE_GATTS_UUID_TYPE_128BIT,
    .uuid = uart_trans_rx_uuid128,
};

// static const gatts_uuid_base_st uuid_tx_define_primay_base = {
//     .type = BLE_GATTS_UUID_TYPE_128BIT,
//     .uuid = define_service_primay_uuid128,
// };

// static const gatts_uuid_base_st gatt_define_tx_base = {
//     .props = ATT_NOTIFY,
//     .type = BLE_GATTS_UUID_TYPE_128BIT,
//     .uuid = define_tx_uuid128,
// };

// static const gatts_uuid_base_st gatt_define_rx_base = {
//     .props = ATT_WRITE_WITHOUT_RESPONSE,
//     .type = BLE_GATTS_UUID_TYPE_128BIT,
//     .uuid = define_rx_uuid128,
// };

//static const gatts_uuid_base_st gatt_image_base = {
//    .props = ATT_READ | ATT_WRITE,
//    .type = BLE_GATTS_UUID_TYPE_128BIT,
//    .uuid = image_uuid128,
//};

static gatts_service_base_st gatts_tx_base;
static gatts_service_base_st gatts_rx_base;
//static gatts_service_base_st gatts_image_base;

gatts_service_base_st  trans_gatts_tx_base;
gatts_service_base_st  trans_gatts_rx_base;


// gatts_service_base_st  gatts_define_tx_base;
// gatts_service_base_st  gatts_define_rx_base;


AT(.sleep_text.sleep)
int app_protocol_tx(u8 *buf, u8 len)
{
    if (!ble_is_connect()) {
        return false;
    }

    #if 0
//    static u8 seq_num = 0;
//
//    buf[0] = seq_num;
//    seq_num++;
//    if (seq_num > 0xf) {
//        seq_num = 0;
//    }
    #endif

    //printf("app_tx:");
    //print_r(buf, len);
    //reset_sleep_delay();

    unsigned int ret = ble_tx_notify(gatts_tx_base.handle, buf, len);

    u32 tick = tick_get();
    printf("b,%d \n",tick);

    return ret;


}

typedef int (*ble_gatt_callback_func)(uint16_t con_handle, uint16_t handle, uint32_t flag, uint8_t *ptr, uint16_t len);

static int gatt_callback_app(uint16_t con_handle, uint16_t handle, uint32_t flag, uint8_t *ptr, uint16_t len)
{
    #if 0 //改为使用自己的BUF设计
//    u8 wptr = ble_cmd_cb.cmd_wptr & BLE_CMD_BUF_MASK;
//
//    printf("BLE_RX len[%d] handle[%d]\n", len, handle);
//    print_r(ptr, len);
//
//    ble_cmd_cb.cmd_wptr++;
//    if (len > BLE_RX_BUF_LEN) {
//        len = BLE_RX_BUF_LEN;
//    }
//    memcpy(ble_cmd_cb.cmd[wptr].buf, ptr, len);
//    ble_cmd_cb.cmd[wptr].len = len;
//    ble_cmd_cb.cmd[wptr].handle = handle;
//    ble_cmd_cb.wakeup = true;
    #else  //写入控制命令
    u32 tick = tick_get();
    printf("a,%d \n",tick);
    extern hub_cbuf_t u_ble_t;
    extern u8 hub_cbuf_write(hub_cbuf_t* h_cbuf,u8* buf,u32 len);
    hub_cbuf_write(&u_ble_t,ptr,len);

    #endif
    //reset_sleep_delay();

    return 0;
}


static int trans_gatt_callback_app(uint16_t con_handle, uint16_t handle, uint32_t flag, uint8_t *ptr, uint16_t len)
{

    extern hub_cbuf_t u_trans_rx;
    extern u8 hub_cbuf_write(hub_cbuf_t* h_cbuf,u8* buf,u32 len);
    hub_cbuf_write(&u_trans_rx,ptr,len);

    reset_sleep_delay();
    return  0;
}

u16 g_user_mtu = 522;
u16 att_get_max_mtu(void)
{
    return g_user_mtu;  //返回值最大限制672
}

// static int define_gatt_callback_app(uint16_t con_handle, uint16_t handle, uint32_t flag, uint8_t *ptr, uint16_t len)
// {
//     return 0;
// }

//static int gatt_image_remote_write_cb(uint16_t con_handle, uint16_t handle, uint32_t flag, uint8_t *ptr, uint16_t len)
//{
//    printf("%s %d\n", __func__, __LINE__);
//    printf("%u %u %u\n", con_handle, handle, flag);
//    #if 1     //写入升级buf
//
//    #endif
//    return 1;
//}
//
//static int gatt_image_remote_read_cb(uint16_t con_handle, uint16_t handle, uint32_t flag, uint8_t *ptr, uint16_t len)
//{
//    printf("%s %d\n", __func__, __LINE__);
//    printf("%u %u %u\n", con_handle, handle, flag);
//
//    return 0;
//}

//static uint8_t local_image[IMAGE_SIZE];

static ble_gatt_characteristic_cb_info_t gatts_app_protocol_rx_cb_info = {
    .att_write_callback_func = gatt_callback_app,
};

static ble_gatt_characteristic_cb_info_t gatts_app_protocol_tx_cb_info = {
    .client_config = 0, //GATT_CLIENT_CONFIG_NOTIFY,
};


static ble_gatt_characteristic_cb_info_t gatts_trans_protocol_rx_cb_info = {
     .att_write_callback_func = trans_gatt_callback_app,
};

static ble_gatt_characteristic_cb_info_t gatts_trans_app_protocol_tx_cb_info = {
    .client_config = 0, //GATT_CLIENT_CONFIG_NOTIFY,
};

// static ble_gatt_characteristic_cb_info_t gatts_app_protocol_define_rx_cb_info = {
//     .att_write_callback_func = define_gatt_callback_app,
// };

// static ble_gatt_characteristic_cb_info_t gatts_app_protocol_define_tx_cb_info = {
//     .client_config = GATT_CLIENT_CONFIG_NOTIFY,
// };


//static ble_gatt_characteristic_cb_info_t gatts_app_protocol_image_cb_info = {
//    .client_config = 0,
//    .value_len = IMAGE_SIZE,
//    .att_write_callback_func = gatt_image_remote_write_cb,
//    .att_read_callback_func = gatt_image_remote_read_cb,
//    .value = local_image,
//};

//static uint8_t image_write_buffer[IMAGE_SIZE];





//static uint16_t image_con_handle;
//static uint16_t image_att_handle;

static void ble_gatt_service_result(struct gatt_service_result *service)
{
//    uint8_t *uuid128 = service->uuid128;
//    uint16_t uuid16 = service->uuid16;
//
//    printf("%s %d\n", __func__, __LINE__);
//    printf("con_handle:%u\n", service->con_handle);
//    printf("uuid16: 0x%04x, uuid128: 0x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x\n", uuid16,
//        uuid128[0], uuid128[1], uuid128[2], uuid128[3], uuid128[4], uuid128[5], uuid128[6], uuid128[7],
//        uuid128[8], uuid128[9], uuid128[10], uuid128[11], uuid128[12], uuid128[13], uuid128[14], uuid128[15]);
}

static void ble_gatt_characteristic_result(struct gatt_characteristic_result *characteristic)
{
//    int i;
//    uint16_t uuid16 = characteristic->uuid16;
//    uint8_t *uuid128 = characteristic->uuid128;
//    uint8_t uuid_16[2];
//    uint8_t uuid_128[16];
//
//    printf("%s %d\n", __func__, __LINE__);
//    printf("con_handle:%u, att_handle:%u\n", characteristic->con_handle, characteristic->att_handle);
//    printf("uuid16: 0x%04x, uuid128: 0x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x\n", uuid16,
//        uuid128[0], uuid128[1], uuid128[2], uuid128[3], uuid128[4], uuid128[5], uuid128[6], uuid128[7],
//        uuid128[8], uuid128[9], uuid128[10], uuid128[11], uuid128[12], uuid128[13], uuid128[14], uuid128[15]);
//
//    uuid_16[0] = (uuid16 & 0xFF00) >> 16;
//    uuid_16[1] = (uuid16 & 0xFF);
//
//    for (i = 0; i < 16; i++) {
//        uuid_128[i] = uuid128[15 - i];
//    }

//    if (gatt_image_base.type == BLE_GATTS_UUID_TYPE_16BIT) {
//        if (memcmp(gatt_image_base.uuid, uuid_16, 2) == 0) {
//            image_con_handle = characteristic->con_handle;
//            image_att_handle = characteristic->att_handle;
//        }
//    } else if (gatt_image_base.type == BLE_GATTS_UUID_TYPE_128BIT) {
//        if (memcmp(gatt_image_base.uuid, uuid_128, 16) == 0) {
//            image_con_handle = characteristic->con_handle;
//            image_att_handle = characteristic->att_handle;
//        }
//    }
}

static void ble_gatt_read_result(struct gatt_read_result *read_result)
{
    printf("%s %d\n", __func__, __LINE__);
    printf("%u %u %u %u\n", read_result->con_handle, read_result->att_handle, read_result->len, read_result->offset);

    int i;
    for (i = 0; i < read_result->len; i++) {
        printf("%u ", read_result->ptr[i]);
    }

    printf("\n");
}

static void ble_gatt_read_complete(struct gatt_read_complete *complete)
{
    printf("%s %d %u %u\n", __func__, __LINE__, complete->con_handle, complete->status);
}

static void ble_gatt_write_complete(struct gatt_read_complete *complete)
{
    printf("%s %d %u %u\n", __func__, __LINE__, complete->con_handle, complete->status);
}

static void ble_gatt_client_event_handler(enum ble_gatt_event_t event, void *data)
{
    switch (event) {
    case GATT_EVENT_SERVICE_RESULT:
        ble_gatt_service_result(data);
        break;
    case GATT_EVENT_CHARACTERISTIC_RESULT:
        ble_gatt_characteristic_result(data);
        break;
    case GATT_EVENT_READ_RESULT:
        ble_gatt_read_result(data);
        break;
    case GATT_EVENT_READ_COMPLETE:
        ble_gatt_read_complete(data);
        break;
    case GATT_EVENT_WRITE_COMPLETE:
        ble_gatt_write_complete(data);
        break;
    default:
        break;
    }
}

//void gatt_image_read(void)
//{
//    ble_gatt_read(image_con_handle, image_att_handle);
//}

//void gatt_image_write(void)
//{
//    int i;
//
//    for (i = 0 ; i < IMAGE_SIZE; i++) {
//        local_image[i] = i % 100;
//    }
//
//    ble_gatt_write(image_con_handle, image_att_handle, local_image, IMAGE_SIZE);
//}

void ble_advertising_report_callback(uint8_t addr_type, uint8_t *addr, uint8_t adv_data_len, const uint8_t *adv_data, char rssi)
{
    int offset = 0;
    uint8_t ad_len;
    uint8_t ad_type;
    uint8_t local_name[BLE_MAX_LOCAL_NAME];

    while (adv_data_len >= (offset + 2)) {
        ad_len = adv_data[offset];
        offset++;
        ad_type = adv_data[offset];
        offset++;
        if (ad_type == 0x09) {
            if ((ad_len > 1) && (ad_len <= BLE_MAX_LOCAL_NAME)) {
                memcpy(local_name, &adv_data[offset], ad_len - 1);
                local_name[ad_len - 1] = '\0';
                printf("[adv report]: [%s] addr type:%u, addr:0x%02x-%02x-%02x-%02x-%02x-%02x\n", local_name,
                       addr_type, addr[0], addr[1], addr[2], addr[3], addr[4], addr[5]);
            }
            break;
        }
        offset--;
        offset += ad_len;
    }
}

void ble_app_blue_fit_rx_callback(u8 *ptr, u16 len)
{
    printf("app_rx:");
	print_r(ptr, len);
    reset_sleep_delay();

	ble_uart_service_write(ptr, len);
}

#if SECURITY_PAY_EN

void gatt_alipay_rx(u8 *cmd, u16 len)
{
    if (func_cb.sta == FUNC_ALIPAY) {
        printf("%s: addr: 0x%x, len: %d\n",__func__, cmd, len);
        print_r(cmd, len);
        reset_sleep_delay();
        alipay_ble_recv_data_handle(cmd, (u32)len);
    }
}

//--------------------------------------------------------
//支付宝
//static const uint8_t alipay_service_primay_uuid128[16]={0xfb,0x34,0x9b,0x5f,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x02,0x38,0x00,0x00};
//const uint8_t alipay_tx_uuid128[16]={0xfb,0x34,0x9b,0x5f,0x80,0x00,0x00,0x80,0x00,0x10,0x00,0x00,0x02,0x4a,0x00,0x00};
//
//static gatts_service_base_st alipay_gatts_tx_base;
//
//static ble_gatt_characteristic_cb_info_t gatts_alipay_cb_info = {
//    .att_write_callback_func = gatt_callback_app,
//};
//
////支付宝
//static const gatts_uuid_base_st alipay_uuid_tx_primay_base = {
//    .type = BLE_GATTS_UUID_TYPE_128BIT,
//    .uuid = alipay_service_primay_uuid128,
//};
//
//static const gatts_uuid_base_st alipay_gatt_tx_base = {
//    .props = ATT_READ|ATT_WRITE|ATT_NOTIFY,
//    .type = BLE_GATTS_UUID_TYPE_128BIT,
//    .uuid = alipay_tx_uuid128,
//};
//
//u8 gatt_alipay_tx(u8 *buf, u16 len)
//{
//    printf("%s: %d\n",__func__, len);
//    if (!ble_is_connect() || func_cb.sta != FUNC_ALIPAY) {
//        return false;
//    }
//    print_r(buf, len);
//    int res = ble_tx_notify(alipay_gatts_tx_base.handle, buf, len);
//    u8 timeout_cnt = 0;
//    //发送失败重发
//    while (res != 0) {
//        timeout_cnt++;
//        WDT_CLR();
//        delay_5ms(5);
//        res = ble_tx_notify(alipay_gatts_tx_base.handle, buf, len);
//        printf("ble_tx_notify retry: %d\n", res);
//        if(timeout_cnt == 10){
//            printf("alipay ble tx error: %d\n", res);
//            break;
//        }
//    }
//
//    return res;
//}

#endif // SECURITY_PAY_EN


//----------------------------------------------------------------------------
void ble_app_watch_process(void)
{
//    if (ble_cmd_cb.cmd_rptr == ble_cmd_cb.cmd_wptr) {
//        ble_cmd_cb.wakeup = false;
//        return;
//    }
//
//    u8 rptr = ble_cmd_cb.cmd_rptr & BLE_CMD_BUF_MASK;
//    ble_cmd_cb.cmd_rptr++;
//    u8 *ptr = ble_cmd_cb.cmd[rptr].buf;
//    u8 len = ble_cmd_cb.cmd[rptr].len;
//    u16 handle = ble_cmd_cb.cmd[rptr].handle;
//
//    if (handle == gatts_rx_base.handle) {
//        ble_app_blue_fit_rx_callback(ptr, len);
//    }
#if SECURITY_PAY_EN
    if (handle == alipay_gatts_tx_base.handle) {
        gatt_alipay_rx(ptr, len);
    }
#endif // SECURITY_PAY_EN
}

bool ble_app_watch_need_wakeup(void)
{
    return false;
}



//----------------------------------------------------------------------------
//
void ble_app_gatts_service_init(void)
{
    int ret = 0;

    ble_set_gap_name(xcfg_cb.le_name, strlen(xcfg_cb.le_name)+1);

    unsigned char service_uuid[2];
    unsigned char notify_uuid[2];
    unsigned char write_uuid[2];

    bsp_sample_ble_get_service_uuid(service_uuid , 2);
    if((service_uuid[0] !=0x00) || (service_uuid[1] !=0x00) ){
        memcpy(&uart_trans_service_primay_uuid128[13], &service_uuid[0], 1);
        memcpy(&uart_trans_service_primay_uuid128[12], &service_uuid[1], 1);
    }

    bsp_sample_ble_get_notify_uuid(notify_uuid , 2);
    if((notify_uuid[0] !=0x00) || (notify_uuid[1] !=0x00)){
        memcpy(&uart_trans_tx_uuid128[13], &notify_uuid[0], 1);
        memcpy(&uart_trans_tx_uuid128[12], &notify_uuid[1], 1);
    }

    bsp_sample_ble_get_write_uuid(write_uuid , 2);
    if((write_uuid[0] !=0x00) || (write_uuid[1] !=0x00) ){
        memcpy(&uart_trans_rx_uuid128[13], &write_uuid[0], 1);
        memcpy(&uart_trans_rx_uuid128[12], &write_uuid[1], 1);
    }




    ret = ble_gatts_service_add(BLE_GATTS_SRVC_TYPE_PRIMARY,
                                        uuid_tx_primay_base.uuid,
                                        uuid_tx_primay_base.type,
                                        NULL);

    ret = ble_gatts_characteristic_add(gatt_tx_base.uuid,
                                       gatt_tx_base.type,
                                       gatt_tx_base.props,
                                       &gatts_tx_base.handle,
                                       &gatts_app_protocol_tx_cb_info);      //characteristic

    ret = ble_gatts_characteristic_add(gatt_rx_base.uuid,
                                       gatt_rx_base.type,
                                       gatt_rx_base.props,
                                       &gatts_rx_base.handle,
                                       &gatts_app_protocol_rx_cb_info);      //characteristic

    //new
    ret = ble_gatts_service_add(BLE_GATTS_SRVC_TYPE_PRIMARY,
                                       uuid_tx_trans_primay_base.uuid,
                                       uuid_tx_trans_primay_base.type,
                                       NULL);

    ret = ble_gatts_characteristic_add(gatt_trans_tx_base.uuid,
                                       gatt_trans_tx_base.type,
                                       gatt_trans_tx_base.props,
                                       &trans_gatts_tx_base.handle,
                                       &gatts_trans_app_protocol_tx_cb_info);

    ret = ble_gatts_characteristic_add(gatt_trans_rx_base.uuid,
                                       gatt_trans_rx_base.type,
                                       gatt_trans_rx_base.props,
                                       &trans_gatts_rx_base.handle,
                                       &gatts_trans_protocol_rx_cb_info);

    // ret = ble_gatts_service_add(BLE_GATTS_SRVC_TYPE_PRIMARY,
    //                                    uuid_tx_define_primay_base.uuid,
    //                                    uuid_tx_define_primay_base.type,
    //                                    NULL);

    // ret = ble_gatts_characteristic_add(gatt_define_tx_base.uuid,
    //                                    gatt_define_tx_base.type,
    //                                    gatt_define_tx_base.props,
    //                                    &gatts_define_tx_base.handle,
    //                                    &gatts_app_protocol_define_rx_cb_info);

    // ret = ble_gatts_characteristic_add(gatt_define_rx_base.uuid,
    //                                    gatt_define_rx_base.type,
    //                                    gatt_define_rx_base.props,
    //                                    &gatts_define_rx_base.handle,
    //                                    &gatts_app_protocol_define_tx_cb_info);

//    ret = ble_gatts_characteristic_add(gatt_image_base.uuid,
//                                       gatt_image_base.type,
//                                       gatt_image_base.props,
//                                       &gatts_image_base.handle,
//                                       &gatts_app_protocol_image_cb_info);      //characteristic
//    att_write_queue_add(image_write_buffer, IMAGE_SIZE); /* we need to add a buffer for this image */

//#if SECURITY_PAY_EN
////  alipay
//    ret = ble_gatts_service_add(BLE_GATTS_SRVC_TYPE_PRIMARY,
//                                        alipay_uuid_tx_primay_base.uuid,
//                                        alipay_uuid_tx_primay_base.type,
//                                        NULL);
//
//    ret = ble_gatts_characteristic_add(alipay_gatt_tx_base.uuid,
//                                       alipay_gatt_tx_base.type,
//                                       alipay_gatt_tx_base.props,
//                                       &alipay_gatts_tx_base.handle,
//                                       &gatts_alipay_cb_info);      //characteristic
//#endif // SECURITY_PAY_EN

    if(ret != BLE_GATTS_SUCCESS){
        printf("gatt err: %d\n", ret);
        return;
    }
}


//----------------------------------------------------------------------------
//
void ble_app_watch_init(void)
{
    ble_app_gatts_service_init();
    user_client_register_event_handler(ble_gatt_client_event_handler);
}

//void ble_app_watch_disconnect_callback(void)
//{
//    bind_sta_set(BIND_NULL);
//}
//
//void ble_app_watch_connect_callback(void)
//{
//
//}

//void ble_app_watch_client_cfg_callback(u16 handle, u8 cfg)
//{
//    if (cfg) {
//        ab_app_sync_info();
//    }
//}
//
////消除报错
//void gui_cover_msg_enqueue(uint8_t index)
//{
//
//}

#endif // (USE_APP_TYPE == USE_AB_APP)
