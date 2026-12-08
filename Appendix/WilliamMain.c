/*
 * EGR 304
 * Local + Remote Signal Speaker Test
 *
 * PIC18F57Q43 Curiosity Nano
 *
 * Audio plays if:
 *   1. Local SW_PUSH button is pressed
 *              OR
 *   2. REMOTE_SIGNAL (RF0) is HIGH
 *
 * While audio is playing:
 *   - Red LED D4 turns ON
 *   - Approximately 1 kHz tone is generated
 *
 * Uses internal DAC1 on RA2.
 * External MCP4911 is bypassed.
 */

#include "mcc_generated_files/system/system.h"

int main(void)
{
    SYSTEM_Initialize();

    // DAC idle at approximately 2.5 V
    DAC1_SetOutput(128);

    // Red LED initially OFF
    dbg_1_SetLow();

    while(1)
    {
        // =========================================
        // CHECK LOCAL BUTTON AND REMOTE SIGNAL
        // =========================================

        // SW_PUSH:
        // 0 = local button pressed
        //
        // REMOTE_SIGNAL:
        // 1 = remote signal HIGH

        if((SW_PUSH_GetValue() == 0) ||
           (REMOTE_SIGNAL_GetValue() == 1))
        {
            // =====================================
            // AUDIO ACTIVE
            // =====================================

            // Red LED ON
            dbg_1_SetHigh();

            // Generate approximately 1 kHz tone

            // High portion
            DAC1_SetOutput(160);
            __delay_us(500);

            // Low portion
            DAC1_SetOutput(96);
            __delay_us(500);
        }
        else
        {
            // =====================================
            // AUDIO INACTIVE
            // =====================================

            // Red LED OFF
            dbg_1_SetLow();

            // DAC idle at approximately 2.5 V
            DAC1_SetOutput(128);
        }
    }

    return 0;
}