/*
 * File:   Warning_ignored.c
 * Author: T00904
 *
 * Created on November 13, 2026, 10:30 AM
 */

#include <stdint.h>
#include <stdbool.h>

//for Clear_No_Call_Warning
#include "mcc_generated_files/pin_manager.h"
#include "mcc_generated_files/tmr0.h"
#include "mcc_generated_files/uart1.h"
#include "mcc_generated_files/dma1.h"
#include "mcc_generated_files/dma2.h"

extern void PIN_MANAGER_IOC(void);

// 消除未呼叫警告 假裝有使用這些函數
void Clear_No_Call_Warning(void) {
    uint8_t i = 0U;
    if (i == 1U) {
        PIN_MANAGER_IOC();
    } else if (i == 2U) {
        TMR0_StartTimer();
        TMR0_StopTimer();
        uint8_t tmp_tmr0 = TMR0_ReadTimer();
        TMR0_Reload(0);
        TMR0_WriteTimer(0U);
    } else if (i == 3U) {
    } else if (i == 4U) {
        bool tmp_bit0 = UART1_is_tx_ready();
        bool tmp_bit1 = UART1_is_rx_ready();
        bool tmp_bit2 = UART1_is_tx_done();
        uart1_status_t tmp_status = UART1_get_last_status();
        UART1_Write(0U);
        uint8_t tmp = UART1_Read();
    } else if (i == 5U) {
        DMA1_SelectSourceRegion(0U);
        DMA1_SetSourceAddress(0U);
        DMA1_SetDestinationAddress(0U);
        DMA1_SetSourceSize(0U);
        DMA1_SetDestinationSize(0U);
        uint24_t tmp_uint24_1 = DMA1_GetSourcePointer();
        uint16_t tmp_uint16_1 = DMA1_GetDestinationPointer();
        DMA1_SetStartTrigger(0U);
        DMA1_SetAbortTrigger(0U);
        DMA1_StartTransfer();
        DMA1_StartTransferWithTrigger();
        DMA1_StopTransfer();
        DMA1_SetDMAPriority(0U);
    } else if (i == 6U) {
        DMA2_SelectSourceRegion(0U);
        DMA2_SetSourceAddress(0U);
        DMA2_SetDestinationAddress(0U);
        DMA2_SetSourceSize(0U);
        DMA2_SetDestinationSize(0U);
        uint24_t tmp_uint24_2 = DMA2_GetSourcePointer();
        uint16_t tmp_uint16_2 = DMA2_GetDestinationPointer();
        DMA2_SetStartTrigger(0U);
        DMA2_SetAbortTrigger(0U);
        DMA2_StartTransfer();
        DMA2_StartTransferWithTrigger();
        DMA2_StopTransfer();
        DMA2_SetDMAPriority(0U);

    } else {

    }
}