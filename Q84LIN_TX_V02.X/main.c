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

//20261130 PIC18F26Q84_TX_V01 CRC32:FA1D93CD
//使用UART mode TX，會多一個break信號，程式要做修改
//LIN_sendBreak(); 這行保留
// UART1_Write(0x00); 這行要刪除
// MISRA C:2012 Compliance Check (Cppcheck) failed with 56 issue(s)

//20261208 PIC18F26Q84_TX_V02 CRC32:70C2CB31
//修正信號順序依mode,day/night,P/N
//MISRA C:2012 Compliance Check (Cppcheck) failed with 56 issue(s)

#include "mcc_generated_files/mcc.h"
#include "BOARD.h"


/*
                         Main application
 */
int main(void)
{
    // Initialize the device
    SYSTEM_Initialize();
    board_init();

    // If using interrupts in PIC18 High/Low Priority Mode you need to enable the Global High and Low Interrupts
    // If using interrupts in PIC Mid-Range Compatibility Mode you need to enable the Global Interrupts
    // Use the following macros to:

    // Enable the Global Interrupts
    INTERRUPT_GlobalInterruptEnable();

    // Disable the Global Interrupts
    // INTERRUPT_GlobalInterruptDisable();
    lin_state_t tmp_state;

    while (1)
    {
    // Add your application code
    CLRWDT();
    tmp_state = LIN_handler();
    board_update();
    }

    return 0;
}
/**
 End of File
*/