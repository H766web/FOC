

/* ************************************************************************
 * 开源声明
 * 龙邱云台控制代码开源发布，
 * 欢迎用于科研、学习及产品开发。
 * 复制、修改、分发时请保留本声明，
 * 不构成任何形式的质量或适用性担保。
 *---------------------------------------------------------------
 * 以下代码只负责构帧和校验，发送函数由具体平台实现，
 * 例如 STM32 HAL 可使用 HAL_UART_Transmit()
 * 所有多字节数值均为小端序。例如 0x0708 → 字节序 08 07 00 00。
 *************************************************************************/
#include <stdint.h>
#include <string.h>
 
#define LQ_ADDR_YAW       0x01
#define LQ_ADDR_PITCH     0x02
#define LQ_ADDR_BROADCAST 0xFF
 
static uint8_t lq_checksum(const uint8_t *buf, uint8_t len)
{
    uint16_t sum = 1;
    for (uint8_t i = 0; i < len - 1; i++) {
        sum += buf[i];
    }
    return (uint8_t)sum;
}
 
static uint8_t lq_build_frame(uint8_t addr, uint8_t cmd,
                              const uint8_t *data, uint8_t data_len,
                              uint8_t *out)
{
    uint8_t len = (uint8_t)(2 + 1 + 1 + 1 + data_len + 1);
    out[0] = 0xAA;
    out[1] = 0x55;
    out[2] = len;
    out[3] = addr;
    out[4] = cmd;
    if (data_len > 0 && data != 0) {
        memcpy(&out[5], data, data_len);
    }
    out[len - 1] = lq_checksum(out, len);
    return len;
}
 
uint8_t lq_make_enable(uint8_t addr, uint8_t enable, uint8_t *out)
{
    uint8_t data[3] = {0xA5, enable ? 0x01 : 0x00, 0x00};
    return lq_build_frame(addr, 0x10, data, sizeof(data), out);
}
 
uint8_t lq_make_speed(uint8_t addr, uint8_t dir, int32_t speed_0p1_dps,
                      uint16_t acc, uint8_t sync, uint8_t *out)
{
    uint8_t data[8];
    data[0] = dir;
    data[1] = (uint8_t)(speed_0p1_dps);
    data[2] = (uint8_t)(speed_0p1_dps >> 8);
    data[3] = (uint8_t)(speed_0p1_dps >> 16);
    data[4] = (uint8_t)(speed_0p1_dps >> 24);
    data[5] = (uint8_t)(acc);
    data[6] = (uint8_t)(acc >> 8);
    data[7] = sync;
    return lq_build_frame(addr, 0x20, data, sizeof(data), out);
}
 
uint8_t lq_check_frame(const uint8_t *buf, uint8_t len)
{
    if (len < 6) return 0;
    if (buf[0] != 0xAA || buf[1] != 0x55) return 0;
    if (buf[2] != len) return 0;
    return lq_checksum(buf, len) == buf[len - 1];
}
