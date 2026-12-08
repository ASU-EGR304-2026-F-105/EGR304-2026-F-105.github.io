/*
 * Button on RB5 lights the Curiosity Nano LED.
 * The switch has no external resistor. The internal pull-up holds RB5
 * high, and pressing the button shorts it to ground.
 * LED0 is RF3 and lights when that pin is driven low.
 * While the LED is on, RF1 is high. While the LED is off, RF1 is low.
 */
#include <xc.h>

static void pins_init(void)
{
    ANSELBbits.ANSELB5 = 0;
    TRISBbits.TRISB5 = 1;
    WPUBbits.WPUB5 = 1;

    ANSELFbits.ANSELF3 = 0;
    LATFbits.LATF3 = 1;
    TRISFbits.TRISF3 = 0;

    /* RF1 follows the LED: low until the button turns the LED on. */
    ANSELFbits.ANSELF1 = 0;
    LATFbits.LATF1 = 0;
    TRISFbits.TRISF1 = 0;
    RF1PPS = 0x00;
}

int main(void)
{
    pins_init();

    while (1) {
        if (PORTBbits.RB5 == 0u) {
            LATFbits.LATF3 = 0;
            LATFbits.LATF1 = 1;
        } else {
            LATFbits.LATF3 = 1;
            LATFbits.LATF1 = 0;
        }
    }
}
