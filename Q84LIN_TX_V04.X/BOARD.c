#include "BOARD.h"
#include "LED.h"
#include "SWITCH.h"
// #include "Warning_ignored.h"
#include "Warning_ignored.h"
// #include "timer.h"
#include "lin_master_dma.h"
#include "mcc_generated_files/tmr0.h"
#include <xc.h>

extern uint8_t tx_id00_buf[8];
extern uint8_t tx_id01_buf[8];

#define ON (1U)
#define OFF (0U)
#define DATA_LENGTH (8U)

#define HI_BEAM_MASK ((uint8_t)0x80U)
#define MODE_POS_MASK ((uint8_t)0x01U)
#define MODE_DRL_MASK ((uint8_t)0x02U)
#define CONTROL_LOW_BEAM_MASK ((uint8_t)0x02U)
#define CONTROL_HIGH_BEAM_MASK ((uint8_t)0x01U)

#define MODE_OFF (0U)
#define MODE_POS (1U)
#define MODE_AUTO (2U)
#define MODE_LO_BEAM (3U)
#define MODE_COUNT (4U)

#define CONTROL_NIGHT_P (0U)
#define CONTROL_NIGHT_N (1U)
#define CONTROL_DAY_P (2U)
#define CONTROL_DAY_N (3U)
#define CONTROL_COUNT (4U)

static uint8_t mode = MODE_OFF;
static uint8_t controlMode = CONTROL_NIGHT_P;
static uint8_t ledOff = OFF;
static uint8_t hiBeam = OFF;
static uint8_t linData[DATA_LENGTH];

uint16_t Rcount;
uint16_t Lcount;

static const uint8_t ledOffData[DATA_LENGTH] = {
    0x31U, 0x08U, 0x34U, 0x00U, 0x04U, 0xB0U, 0x87U, 0xBEU};

/* controlMode order: NIGHT_P, DAY_P, NIGHT_N, DAY_N. */
static const uint8_t linDataTable[MODE_COUNT][CONTROL_COUNT][DATA_LENGTH] = {
        /* MODE_OFF */
        {
            {0x24U, 0x08U, 0x31U, 0x00U, 0x04U, 0xB0U, 0x88U, 0xBEU},
            {0x24U, 0x09U, 0x71U, 0x00U, 0x07U, 0xB0U, 0x88U, 0xBEU},
            {0x24U, 0x0AU, 0x29U, 0x00U, 0x04U, 0xB0U, 0xA3U, 0xBEU},
            {0x24U, 0x0BU, 0x69U, 0x00U, 0x04U, 0xB0U, 0x99U, 0xBEU}},
        /* MODE_POS */
        {
            {0x24U, 0x08U, 0x32U, 0x00U, 0x07U, 0xB0U, 0x88U, 0xBEU},
            {0x24U, 0x08U, 0x72U, 0x00U, 0x07U, 0xB0U, 0x88U, 0xBFU},
            {0x24U, 0x08U, 0x2AU, 0x00U, 0x07U, 0xB0U, 0xA2U, 0xBEU},
            {0x24U, 0x08U, 0x6AU, 0x00U, 0x07U, 0xB0U, 0xA3U, 0xBEU}},
        /* MODE_AUTO */
        {
            {0x24U, 0x08U, 0xB4U, 0x00U, 0x0FU, 0xB0U, 0x74U, 0xBEU},
            {0x24U, 0x08U, 0xB4U, 0x00U, 0x0FU, 0xB0U, 0x74U, 0xBEU},
            {0x24U, 0x08U, 0x2CU, 0x00U, 0x04U, 0xB0U, 0x8CU, 0xBEU},
            {0x24U, 0x08U, 0x6CU, 0x00U, 0x04U, 0xB0U, 0x9EU, 0xBEU}},
        /* MODE_LO_BEAM */
        {
            {0x24U, 0x08U, 0x33U, 0x00U, 0x0FU, 0xB0U, 0x88U, 0xBEU},
            {0x24U, 0x08U, 0x33U, 0x00U, 0x0FU, 0xB0U, 0x88U, 0xBEU},
            {0x24U, 0x08U, 0x2BU, 0x00U, 0x0FU, 0xB0U, 0x99U, 0xBEU},
            {0x24U, 0x08U, 0x2BU, 0x00U, 0x0FU, 0xB0U, 0x99U, 0xBEU}}};

//11 09 25 8C 00 9C FF FF
uint8_t tx_id00_buf[8] = {0x24, 0x88, 0xB4, 0x8C, 0x00, 0x9C, 0xFF, 0xFF};
uint8_t tx_id01_buf[8] = {0x24, 0x88, 0xB4, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t rx_id10_buf[8];

// 建立多 ID 排程表
lin_schedule_entry_t lin_schedule[] = {
    { 0x80, LIN_DIR_TX, tx_id00_buf, 20, false},
    {0xC1, LIN_DIR_TX, tx_id01_buf, 20, false},
    {0x10, LIN_DIR_RX, rx_id10_buf, 20, false}
};

#define SCHED_COUNT (sizeof(lin_schedule) / sizeof(lin_schedule[0]))

static void PublishLinData(const uint8_t *sourceData) {
  uint8_t index;
  uint8_t globalInterruptWasEnabled;

  globalInterruptWasEnabled = INTCON0bits.GIE;
  INTCON0bits.GIE = 0;
  for (index = 0U; index < DATA_LENGTH; ++index) {
    tx_id01_buf[index] = sourceData[index];
  }
  // 這2個BYTE必須相同，否則hiBeam會閃爍
  tx_id00_buf[0] = tx_id01_buf[0];
  tx_id00_buf[1] = tx_id01_buf[1];
  tx_id00_buf[2] = tx_id01_buf[2];
  INTCON0bits.GIE = globalInterruptWasEnabled;
}

void board_init(void) {
  // 2. 註冊 TMR0 1ms 時基中斷
  DMA_SetDMAPriority();
  TMR0_SetInterruptHandler(LIN_DMA_Tick1ms);
  LIN_DMA_Init();
  LIN_DMA_SetSchedule(lin_schedule, SCHED_COUNT);

  LED_Init();
  Clear_No_Call_Warning();
  swState_update();
  //  TMR2_init();
}

void swSetModeControl(void) {
  mode = MODE_OFF;
  controlMode = CONTROL_NIGHT_P;

  if (sw.pos.is_on() == ON) {
    mode |= MODE_POS_MASK;
  }

  if (sw.drl.is_on() == ON) {
    mode |= MODE_DRL_MASK;
  }

  if (sw.loBeam.is_on() == ON) {
    controlMode |= CONTROL_LOW_BEAM_MASK;
  }

  if (sw.hiBeam.is_on() == ON) {
    controlMode |= CONTROL_HIGH_BEAM_MASK;
  }

  ledOff = sw.turnLeft.is_on();
  hiBeam = sw.turnRight.is_on();
}

void swSetLED(void) {
  if (sw.pos.is_on() == ON) {
    led.pos.on();
  } else {
    led.pos.off();
  }

  if (sw.drl.is_on() == ON) {
    led.drl.on();
  } else {
    led.drl.off();
  }

  if (sw.loBeam.is_on() == ON) {
    led.loBeam.on();
  } else {
    led.loBeam.off();
  }

  if (sw.hiBeam.is_on() == ON) {
    led.hiBeam.on();
  } else {
    led.hiBeam.off();
  }

  if (sw.turnLeft.is_on() == ON) {
    led.turnLeft.on();
  } else {
    led.turnLeft.off();
  }

  if (sw.turnRight.is_on() == ON) {
    led.turnRight.on();
  } else {
    led.turnRight.off();
  }

  //  if (tmr2.R_CNT.get() > 0U) {
  //    led.turnLeftResponse.on();
  //  } else {
  //    led.turnLeftResponse.off();
  //  }
  //
  //  if (tmr2.L_CNT.get() > 0U) {
  //    led.turnRightResponse.on();
  //  } else {
  //    led.turnRightResponse.off();
  //  }
}

void swSetDATA(void) {
  uint8_t index;
  const uint8_t *selectedData;

  if (ledOff == ON) {
    selectedData = ledOffData;
  } else if ((mode < MODE_COUNT) && (controlMode < CONTROL_COUNT)) {
    selectedData = linDataTable[mode][controlMode];
  } else {
    /* Deterministic fallback: OFF / NIGHT / P. */
    selectedData = linDataTable[MODE_OFF][CONTROL_NIGHT_P];
  }

  for (index = 0U; index < DATA_LENGTH; ++index) {
    linData[index] = selectedData[index];
  }

  if (ledOff != ON) {
    if (hiBeam == ON) {
      linData[1] = (uint8_t)(linData[1] | HI_BEAM_MASK);
    } else {
      linData[1] = (uint8_t)(linData[1] & (uint8_t)(~HI_BEAM_MASK));
    }
  }
}

void board_update(void) {
  swState_update();
  swSetModeControl();
  swSetDATA();
  PublishLinData(linData);
  swSetLED();
}
