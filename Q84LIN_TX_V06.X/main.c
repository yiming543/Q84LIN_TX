/**
  Generated Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This is the main file generated using PIC10 / PIC12 / PIC16 / PIC18 MCUs

  Description:
    This header file provides implementations for driver APIs for all modules selected in the GUI.
    Generation Information :
        Product Revision  :  PIC10 / PIC12 / PIC16 / PIC18 MCUs - 1.81.8
        Device            :  PIC18F26Q84
        Driver Version    :  2.00
 */

// 20261207 Q84LIN_TX_V03 CRC:NA
// DEMO-CAN_bridge
// MISRA C:2012 Compliance Check (Cppcheck) failed with 26 issue(s)

//20261208 Q84LIN_TX_V04 CRC:43EF82FC
//修正控制信號順序，依mode,day/night,P/N
//MISRA C:2012 Compliance Check (Cppcheck) failed with 26 issue(s)

//20261208 Q84LIN_TX_V05 CRC:1142A81A
//修正LIN_ProtectedId bug.
//MISRA C:2012 Compliance Check (Cppcheck) failed with 26 issue(s)


//20261209 Q84LIN_TX_V06 CRC:1142A81A
//修正VScode問題
//MISRA C:2012 Compliance Check (Cppcheck) failed with 26 issue(s)

#include "BOARD.h"
#include "lin_master_dma.h"
#include "mcc_generated_files/mcc.h"

/*
                         Main application
 */
int main(void) {
    // Initialize the device
    SYSTEM_Initialize();
    board_init();

    // Enable high priority global interrupts
    INTERRUPT_GlobalInterruptHighEnable();
    // Enable low priority global interrupts.
    INTERRUPT_GlobalInterruptLowEnable();

    while (1) {
        // Add your application code
        LIN_DMA_Task();
        board_update();
    }
    return 0;
}
/**
 End of File
 */
