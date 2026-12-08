#include "mcc_generated_files/system/system.h"
#include <stdint.h>

// Audio detection settings
#define AUDIO_THRESHOLD   150
#define AUDIO_WINDOW      50
#define SIGNAL_HOLD_COUNT 500


// =============================================
// READ MICROPHONE
// =============================================

static uint16_t read_mic(void)
{
    // RA0 / ANA0 / MIC
    ADPCH = 0x00;

    // Start ADC conversion
    ADCON0bits.GO = 1;

    // Wait until conversion is complete
    while(ADCON0bits.GO);

    // Return 12-bit ADC result
    return ADRES;
}


// =============================================
// MAIN
// =============================================

int main(void)
{
    uint16_t sample;

    uint16_t minSample = 4095;
    uint16_t maxSample = 0;

    uint16_t windowCount = 0;
    uint16_t signalCounter = 0;

    SYSTEM_Initialize();


    // =========================================
    // ADC CONFIGURATION
    // =========================================

    ADCON0bits.FM = 1;
    ADCON0bits.CS = 1;
    ADCON0bits.ON = 1;


    // =========================================
    // INITIAL OUTPUT STATES
    // =========================================

    LED_TEST_SetLow();
    IO_RA1_SetLow();


    while(1)
    {
        // =====================================
        // BUTTON PRESSED
        // =====================================

        if(BUTTON_GetValue() == 0)
        {
            // ---------------------------------
            // READ MICROPHONE
            // ---------------------------------

            sample = read_mic();


            // ---------------------------------
            // FIND MINIMUM AND MAXIMUM SAMPLE
            // ---------------------------------

            if(sample < minSample)
            {
                minSample = sample;
            }

            if(sample > maxSample)
            {
                maxSample = sample;
            }

            windowCount++;


            // ---------------------------------
            // CHECK FOR AUDIO
            // ---------------------------------

            if(windowCount >= AUDIO_WINDOW)
            {
                // Peak-to-peak microphone signal
                if((maxSample - minSample) > AUDIO_THRESHOLD)
                {
                    // Audio detected.
                    //
                    // Keep RA1 and LED active
                    // for approximately 50 ms.
                    signalCounter = SIGNAL_HOLD_COUNT;
                }

                // Reset measurement window
                minSample = 4095;
                maxSample = 0;
                windowCount = 0;
            }


            // ---------------------------------
            // OUTPUT SIGNAL + LED
            // ---------------------------------

            if(signalCounter > 0)
            {
                // Microphone audio detected
                IO_RA1_SetHigh();
                LED_TEST_SetHigh();

                signalCounter--;
            }
            else
            {
                // Button is pressed, but
                // microphone is currently quiet
                IO_RA1_SetLow();
                LED_TEST_SetLow();
            }


            // Approximately 8-9 kHz sampling
            __delay_us(100);
        }


        // =====================================
        // BUTTON RELEASED
        // =====================================

        else
        {
            // No output signal
            IO_RA1_SetLow();

            // LED OFF
            LED_TEST_SetLow();

            // Reset audio detection
            minSample = 4095;
            maxSample = 0;
            windowCount = 0;
            signalCounter = 0;
        }
    }

    return 0;
}   