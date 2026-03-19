#include "include.h"
#include "list.h"
#if SECURITY_PAY_EN

struct Node* csi_head = NULL;

uint32_t csi_get_size(void *ptr)
{
    uint32_t size = 0;
    memcpy(&size, ptr - 4, 4);
    return size;
}


void *csi_malloc(uint32_t size)
{
    printf("%s, size: 0x%x\n", __func__, size);
    void *pt = func_zalloc(size);
    if (pt == NULL) {
        printf("pt == NULL\n");
        return NULL;
    }
    insertNode(&csi_head, pt);
    return pt;
}

void csi_free(void *pt)
{
    printf("%s, pt: 0x%x\n", __func__, pt);
    deleteNode(&csi_head, pt);
//    func_free(pt);
}

//
void *csi_calloc(uint32_t nblock, uint32_t size)
{
    printf("%s\n", __func__);
    uint32_t temp_size = nblock * size;
    void    *start_ptr = func_zalloc(temp_size + 4);
    memset(start_ptr, 0, temp_size);
    memcpy(start_ptr, &temp_size, 4);
    return start_ptr + 4;
}

void *csi_realloc(void *pt, uint32_t size)
{
    // printf("%s, 0x%x\n", __func__);
    void *temp_pt = pt;
    u32   pt_size = csi_get_size(pt);
    // printf("%s:  pt_size: 0x%x   size: 0x%x\n", __func__, pt_size, size);
    void *new_space_ptr;
    if (size <= pt_size) {
        memcpy(pt - 4, &size, 4);
        memcpy(pt, temp_pt, size);
        memset(pt + size, 0, pt_size - size);
        printf("size: 0x%x pt_size: %lx\n", size, pt_size);
        return pt;
    } else {
        new_space_ptr = csi_malloc(size);
        printf("new_space_ptr: %lx\n", csi_get_size(new_space_ptr));
        memcpy(new_space_ptr, pt, pt_size);
        func_free(pt);
        // printf("%s:  new_space_ptr: 0x%lx\n", __func__, new_space_ptr);
        return new_space_ptr;
    }
}

#define	_U	01
#define	_L	02
#define	_N	04
#define	_S	010
#define _P	020
#define _C	040
#define _X	0100
#define	_B	0200

#define _CTYPE_DATA_0_127 \
	_C,	_C,	_C,	_C,	_C,	_C,	_C,	_C, \
	_C,	_C|_S, _C|_S, _C|_S,	_C|_S,	_C|_S,	_C,	_C, \
	_C,	_C,	_C,	_C,	_C,	_C,	_C,	_C, \
	_C,	_C,	_C,	_C,	_C,	_C,	_C,	_C, \
	_S|_B,	_P,	_P,	_P,	_P,	_P,	_P,	_P, \
	_P,	_P,	_P,	_P,	_P,	_P,	_P,	_P, \
	_N,	_N,	_N,	_N,	_N,	_N,	_N,	_N, \
	_N,	_N,	_P,	_P,	_P,	_P,	_P,	_P, \
	_P,	_U|_X,	_U|_X,	_U|_X,	_U|_X,	_U|_X,	_U|_X,	_U, \
	_U,	_U,	_U,	_U,	_U,	_U,	_U,	_U, \
	_U,	_U,	_U,	_U,	_U,	_U,	_U,	_U, \
	_U,	_U,	_U,	_P,	_P,	_P,	_P,	_P, \
	_P,	_L|_X,	_L|_X,	_L|_X,	_L|_X,	_L|_X,	_L|_X,	_L, \
	_L,	_L,	_L,	_L,	_L,	_L,	_L,	_L, \
	_L,	_L,	_L,	_L,	_L,	_L,	_L,	_L, \
	_L,	_L,	_L,	_P,	_P,	_P,	_P,	_C

#define _CTYPE_DATA_128_255 \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0, \
	0,	0,	0,	0,	0,	0,	0,	0

const char __ctype__[1 + 256] = { 0, _CTYPE_DATA_0_127, _CTYPE_DATA_128_255 };

#ifndef _MB_CAPABLE
_CONST
#endif
__IMPORT char *__ctype_ptr__ = __ctype__;

int rand(void)
{
    // printf("%s\n", __func__);
    return get_random(0x7fff);
}

void srand(unsigned int seed)
{
    printf("%s:%x\n", __func__, seed);
}

int sscanf(char *s, const char *format, ...)
{
    if ((format[0] == '%') && (format[1] == '[') && (format[2] == '^') &&
        (format[3] == '#') && (format[4] == ']')) {
        va_list param;
        va_start(param, format);

        u16   n      = 0;
        char *ptr    = s;
        char  buf[2] = { 0 };
        memset(buf, 0, 2);
        uint32_t *des;

        printf("s:%s, param:%s, format:%s\n", s, param, format);
        print_r(param, 10);

        u32 **param1 = param;

        while (*ptr != '#') {
            n++;
            ptr++;
        }

        ptr -= n;
        des = *param1;
        //    printf("1---> n = %d, ptr:%x\n", n, ptr);
        memcpy(des, ptr, n);
        ptr += n;
        n = 0;
        //    printf("1---->buf1:%s\n", des);

        while (*ptr == '#') {
            ptr++;
        }

        va_arg(param, u32);
        u32 **param2 = param;
        while (*ptr != '#') {
            n++;
            ptr++;
        }

        ptr -= n;
        //    printf("2---> n = %d, ptr:%x\n", n, ptr);
        des = *param2;
        memcpy(des, ptr, n);
        ptr += n;
        n = 0;

        while (*ptr == '#') {
            ptr++;
        }
        //
        va_arg(param, u32);
        u32 **param3 = param;
        while (*ptr != '#') {
            n++;
            ptr++;
        }
        memcpy(buf, ptr - n, n);
        des  = *param3;
        *des = atoi(buf);
        n    = 0;
        va_end(param);
        return 3;
    } else {
        printf("sscanf format not correct:%s\n", format);
        return 0;
    }
}

void write32(uint8_t* buffer, uint32_t value)
{
    buffer[0] = value & 0xff;
    buffer[1] = (value>>8) & 0xff;
    buffer[2] = (value>>16) & 0xff;
    buffer[3] = (value>>24) & 0xff;
}

uint32_t read32(const uint8_t* buffer)
{
    uint32_t result = 0;
    result |= buffer[0];       // 将第一个字节放在最低位
    result |= buffer[1] << 8;  // 将第二个字节放在次低位
    result |= buffer[2] << 16;  // 将第三个字节放在次高位
    result |= buffer[3] << 24;  // 将第四个字节放在最高位
    return result;
}

#endif // SECURITY_PAY_EN



