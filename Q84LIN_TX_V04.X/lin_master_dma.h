/* 
 * File:   lin_host_dma.h
 * Author: T00904
 * Comments:
 * Revision history: V1.0
 */

#ifndef LIN_MASTER_DMA_H
#define LIN_MASTER_DMA_H

#include <stdint.h>
#include <stdbool.h>

#define LIN_DATA_LEN  (8U)

typedef enum {
    LIN_DIR_TX = 0,  // Host 發送 8 bytes (Master Write)
    LIN_DIR_RX = 1   // Host 接收 8 bytes (Master Read)
} lin_dir_t;

typedef struct {
    uint8_t   id;             // 6-bit LIN ID (0x00 ~ 0x3F)
    lin_dir_t dir;            // 傳輸方向
    uint8_t   *data_ptr;      // 指向長度為 8 的資料陣列
    uint16_t  slot_delay_ms;  // 封包結束後到下一個 ID 的間隔 (ms)，建議 >= 15ms
    bool      last_status;    // 最近一次通訊結果 (true=成功, false=超時或Checksum錯誤)
} lin_schedule_entry_t;

void LIN_DMA_Init(void);
void LIN_DMA_SetSchedule(lin_schedule_entry_t *table, uint8_t count);
void LIN_DMA_Task(void);
void LIN_DMA_Tick1ms(void);

#endif

