/*
 * File: lin_host_dma.c
 */

#include "lin_master_dma.h"
#include "mcc_generated_files/dma1.h"
#include "mcc_generated_files/dma2.h"
#include "mcc_generated_files/interrupt_manager.h"
#include <stdint.h>
#include <xc.h>

#define LIN_DMA_TX_CHANNEL 0u
#define LIN_DMA_RX_CHANNEL 1u
#define LIN_MIN_SLOT_DELAY_MS 15u
#define LIN_HEADER_TIMEOUT_MS 10u
#define LIN_TX_RESPONSE_TIMEOUT_MS 15u
#define LIN_RX_FRAME_TIMEOUT_MS 25u

typedef enum {
    LIN_STATE_IDLE,
    LIN_STATE_WAIT_PID,
    LIN_STATE_TX_DMA_BUSY,
    LIN_STATE_RX_DMA_BUSY
} lin_bus_state_t;

static lin_bus_state_t bus_state = LIN_STATE_IDLE;
static volatile uint16_t tick_ms;
static uint16_t slot_started_ms;
static uint16_t slot_delay_ms;
static uint16_t frame_started_ms;
static uint16_t tx_started_ms;

static lin_schedule_entry_t *sched_table;
static uint8_t sched_count;
static uint8_t current_slot;

static volatile bool tx_dma_done;
static volatile bool rx_dma_done;
static volatile uint8_t dma_rx_pid;
static volatile uint8_t dma_rx_data[LIN_DATA_LEN + 1u];
static volatile uint8_t dma_tx_data[LIN_DATA_LEN];

static void LIN_DMA1_TxComplete_ISR(void) {
    tx_dma_done = true;
}

static void LIN_DMA2_RxComplete_ISR(void) {
    rx_dma_done = true;
}

static uint16_t LIN_Now(void) {
    bool gie_high = INTCON0bits.GIEH;
    INTERRUPT_GlobalInterruptHighDisable();
    uint16_t now = tick_ms;
    INTCON0bits.GIEH = gie_high;
    return now;
}

static bool LIN_Elapsed(uint16_t now, uint16_t start, uint16_t delay) {
    return (uint16_t) (now - start) >= delay;
}

static uint8_t LIN_ProtectedId(uint8_t id) {
    uint8_t protected_id = id & 0x3Fu;
    uint8_t parity0 = (protected_id ^ (protected_id >> 1) ^ (protected_id >> 2) ^ (protected_id >> 4)) & 1u;
    uint8_t parity1 = ((protected_id >> 1) ^ (protected_id >> 3) ^ (protected_id >> 4) ^ (protected_id >> 5)) ^ 1u;
    return (uint8_t) (protected_id | (parity0 << 6) | (parity1 << 7));
}

static void LIN_StopDma(void) {
    DMASELECT = LIN_DMA_TX_CHANNEL;
    DMAnCON0 = 0;
    DMASELECT = LIN_DMA_RX_CHANNEL;
    DMAnCON0 = 0;
}

static void LIN_ArmRxDma(volatile uint8_t *destination, uint16_t count) {
    DMASELECT = LIN_DMA_RX_CHANNEL;
    DMAnCON0 = 0;
    /* cppcheck-suppress misra-c2012-11.4 */
    DMAnDSA = (uint16_t) ((uintptr_t) destination & 0xFFFFu);
    DMAnDSZ = count;
    PIR6bits.DMA2DCNTIF = 0;
    rx_dma_done = false;
    DMAnCON0bits.EN = 1;
    DMAnCON0bits.SIRQEN = 1;
}

static void LIN_StartTxResponse(lin_schedule_entry_t *slot, uint16_t now) {
    for (uint8_t i = 0; i < LIN_DATA_LEN; i++) {
        dma_tx_data[i] = slot->data_ptr[i];
    }

    DMASELECT = LIN_DMA_TX_CHANNEL;
    DMAnCON0 = 0;
    DMAnSSA = (uint24_t) dma_tx_data;
    PIR2bits.DMA1SCNTIF = 0;
    tx_dma_done = false;
    tx_started_ms = now;
    bus_state = LIN_STATE_TX_DMA_BUSY;

    // U1TXIF paces the eight payload writes after the echoed PID.
    DMAnCON0bits.EN = 1;
    DMAnCON0bits.SIRQEN = 1;
    U1P2 = LIN_DATA_LEN;
}

static void LIN_ResetFrame(void) {
    U1CON1bits.ON = 0;
    U1P2 = 0;
    U1P3 = 0;
    U1ERRIR = 0;
    U1CON1bits.ON = 1;
}

static void LIN_FinishSlot(lin_schedule_entry_t *slot, bool success, uint16_t now) {
    LIN_StopDma();
    if ((!success) && (bus_state != LIN_STATE_IDLE)) {
        LIN_ResetFrame();
    }

    slot->last_status = success;
    slot_started_ms = now;
    slot_delay_ms = slot->slot_delay_ms;
    if (slot_delay_ms < LIN_MIN_SLOT_DELAY_MS) {
        slot_delay_ms = LIN_MIN_SLOT_DELAY_MS;
    }

    current_slot++;
    if (current_slot >= sched_count) {
        current_slot = 0;
    }
    bus_state = LIN_STATE_IDLE;
}

static bool LIN_TxIdle(void) {
    return U1FIFObits.TXBE && U1ERRIRbits.TXMTIF;
    //    DMA傳送完成，UART傳送完成
}

static void LIN_StartHeader(uint8_t id, uint16_t now) {
    // Flush stale echo before enabling the single-byte PID DMA transfer.
    U1FIFObits.RXBE = 1;
    U1ERRIR = 0;
    U1FIFObits.TXWRE = 0;
    U1CON2bits.C0EN = ((id != 0x3Cu) && (id != 0x3Du));

    U1P2 = 0;
    U1P3 = 0;
    frame_started_ms = now;
    bus_state = LIN_STATE_WAIT_PID;
    LIN_ArmRxDma(&dma_rx_pid, 1);
    U1P1L = id;
}

void DMA_SetDMAPriority(void) {
    // This function is dependant on the PR1WAY CONFIG bit
    PRLOCK = 0x55;
    PRLOCK = 0xAA;
    PRLOCKbits.PRLOCKED = 0;
    DMA1PR = 1;
    DMA2PR = 1;
    PRLOCK = 0x55;
    PRLOCK = 0xAA;
    PRLOCKbits.PRLOCKED = 1;
}

void LIN_DMA_Init(void) {
    LIN_StopDma();
    DMA1_SetSCNTIInterruptHandler(LIN_DMA1_TxComplete_ISR);
    DMA2_SetDCNTIInterruptHandler(LIN_DMA2_RxComplete_ISR);
    LIN_ResetFrame();
    bus_state = LIN_STATE_IDLE;
}

void LIN_DMA_SetSchedule(lin_schedule_entry_t *table, uint8_t count) {
    LIN_StopDma();
    if (bus_state != LIN_STATE_IDLE) {
        LIN_ResetFrame();
    }

    sched_table = table;
    sched_count = count;
    current_slot = 0;
    slot_started_ms = LIN_Now();
    slot_delay_ms = 0;
    bus_state = LIN_STATE_IDLE;
}

void LIN_DMA_Tick1ms(void) {
    tick_ms++;
}

void LIN_DMA_Task(void) {
    if ((sched_table != NULL) && (sched_count != 0U)) {

        uint16_t now = LIN_Now();
        lin_schedule_entry_t *slot = &sched_table[current_slot];
        switch (bus_state) {
            case LIN_STATE_IDLE:
                if (LIN_Elapsed(now, slot_started_ms, slot_delay_ms) && LIN_TxIdle()) {
                    if ((slot->data_ptr == NULL) || ((slot->dir != LIN_DIR_TX) && (slot->dir != LIN_DIR_RX))) {
                        LIN_FinishSlot(slot, false, now);
                    } else {
                        LIN_StartHeader(slot->id & 0x3Fu, now);
                        // 傳送ID，並等待回應
                    }
                }
                break;

            case LIN_STATE_WAIT_PID:
                if (rx_dma_done) {
                    if (dma_rx_pid != LIN_ProtectedId(slot->id) || U1ERRIRbits.TXCIF) { // PID錯誤或傳送失敗
                        LIN_FinishSlot(slot, false, now);
                    } else if (slot->dir == LIN_DIR_TX) { // 傳送資料
                        LIN_StartTxResponse(slot, now);
                    } else { // 接收資料
                        U1P3 = LIN_DATA_LEN;
                        bus_state = LIN_STATE_RX_DMA_BUSY;
                        // The UART puts the received checksum after the payload in U1RXB.
                        LIN_ArmRxDma(dma_rx_data, sizeof dma_rx_data);
                    }
                } else if (U1FIFObits.TXWRE || U1ERRIRbits.TXCIF || LIN_Elapsed(now, frame_started_ms, LIN_HEADER_TIMEOUT_MS)) {
                    // 傳送失敗或逾時
                    LIN_FinishSlot(slot, false, now);
                    NOP();
                } else {
                }
                break;

            case LIN_STATE_TX_DMA_BUSY:
                if (U1FIFObits.TXWRE || U1ERRIRbits.TXCIF) {
                    LIN_FinishSlot(slot, false, now); // 傳送失敗
                } else if (tx_dma_done && LIN_TxIdle()) {
                    LIN_FinishSlot(slot, true, now); // 傳送成功
                } else if (LIN_Elapsed(now, tx_started_ms, LIN_TX_RESPONSE_TIMEOUT_MS)) {
                    LIN_FinishSlot(slot, false, now); // 傳送逾時
                } else {
                }
                break;

            case LIN_STATE_RX_DMA_BUSY:
                if (rx_dma_done) {
                    bool valid = !U1ERRIRbits.CERIF && !U1ERRIRbits.FERIF && !U1ERRIRbits.RXFOIF;
                    if (valid) { // 接收成功
                        for (uint8_t i = 0; i < LIN_DATA_LEN; i++) {
                            slot->data_ptr[i] = dma_rx_data[i];
                        }
                    }
                    LIN_FinishSlot(slot, valid, now); // 接收成功或失敗
                } else if (U1ERRIRbits.RXFOIF || LIN_Elapsed(now, frame_started_ms, LIN_RX_FRAME_TIMEOUT_MS)) {
                    // 接收逾時或FIFO溢位
                    LIN_FinishSlot(slot, false, now);
                } else {
                }
                break;
            default:
                break;
        }
    }
}
