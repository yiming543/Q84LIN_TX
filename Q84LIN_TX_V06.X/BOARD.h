#ifndef OBJECT_BOARD_H
#define OBJECT_BOARD_H

// 初始化函數
// extern void swSetLED(void);
// extern void swSetDATA(void);
extern void board_init(void);
// extern void swState_update(void);
extern void board_update(void);
extern void DMA_SetDMAPriority(void);
#endif // OBJECT_BOARD_H
