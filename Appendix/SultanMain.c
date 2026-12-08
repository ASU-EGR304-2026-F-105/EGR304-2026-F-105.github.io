/*
 * Demo for an Adafruit 128x64 SSD1306 OLED on the PIC18F57Q43 Curiosity Nano.
 *
 *   OLED SDA -> RB2 (Curiosity Nano I2C SDA)
 *   OLED SCL -> RB1 (Curiosity Nano I2C SCL)
 *   OLED VCC -> VTG (the board's target supply, 3.3V from the factory)
 *   OLED GND -> GND
 *   OLED RST, if the breakout brings it out, tied to VTG
 *
 * The panel is at I2C address 0x3C. The yellow LED0 (RF3) blinks if the
 * panel does not answer, and stays on after the screen is up.
 * A high on RA3 draws "transmitting". A low draws " EGR 304 RADIOLINK".
 *
 * RA3 is a digital input. The green LED on RA2 follows that level.
 * RF0 is the gate from the other board. While RF0 is high, RC2 copies
 * RA3 and the speaker path is open. While RF0 is low, RC2 stays low.
 */
#include "Arduino.h"
#include "Adafruit_SSD1306.h"

static Adafruit_SSD1306 display;

static void led_init(void)
{
    /* Curiosity Nano LED0 is RF3, active low. */
    ANSELFbits.ANSELF3 = 0;
    LATFbits.LATF3 = 1;
    TRISFbits.TRISF3 = 0;
}

static void led_blink(uint8_t count)
{
    while (count-- != 0u) {
        LATFbits.LATF3 = 0;
        delay(120);
        LATFbits.LATF3 = 1;
        delay(120);
    }
}

static void pins_init(void)
{
    /* RA3 is a digital input. The partner drives it high or low. */
    ANSELAbits.ANSELA3 = 0;
    TRISAbits.TRISA3 = 1;

    /* Green LED on RA2. High lights it, matching a high on RA3. */
    ANSELAbits.ANSELA2 = 0;
    LATAbits.LATA2 = 0;
    TRISAbits.TRISA2 = 0;

    /* Other board drives RF0 high to open the speaker gate. */
    ANSELFbits.ANSELF0 = 0;
    TRISFbits.TRISF0 = 1;

    /* RC2 is a plain digital output, idle low. */
    ANSELCbits.ANSELC2 = 0;
    LATCbits.LATC2 = 0;
    TRISCbits.TRISC2 = 0;
    RC2PPS = 0x00;
}

static bool ra3_high(void)
{
    return PORTAbits.RA3 != 0u;
}

static bool gate_open(void)
{
    return PORTFbits.RF0 != 0u;
}

static bool show_link(Adafruit_SSD1306 *oled, bool high)
{
    Adafruit_GFX *gfx = &oled->gfx;

    Adafruit_SSD1306_clearDisplay(oled);
    Adafruit_GFX_setTextColor(gfx, SSD1306_WHITE);
    Adafruit_GFX_setTextWrap(gfx, false);

    if (high) {
        /* Size 3 is 18 pixels per letter, so the word is split on two lines. */
        Adafruit_GFX_setTextSize(gfx, 3);
        Adafruit_GFX_setCursor(gfx, 19, 8);
        Adafruit_GFX_print(gfx, "trans");
        Adafruit_GFX_setCursor(gfx, 1, 32);
        Adafruit_GFX_print(gfx, "mitting");
    } else {
        Adafruit_GFX_setTextSize(gfx, 2);
        Adafruit_GFX_setCursor(gfx, 16, 16);
        Adafruit_GFX_print(gfx, " EGR 304");
        Adafruit_GFX_setCursor(gfx, 10, 36);
        Adafruit_GFX_print(gfx, "RADIOLINK");
    }

    return Adafruit_SSD1306_display(oled);
}

int main(void)
{
    led_init();
    pins_init();
    /* Two blinks means this firmware is the one now running. */
    led_blink(2);

    while (1) {
        if (!Adafruit_SSD1306_begin(&display, SSD1306_SWITCHCAPVCC, 0x3C)) {
            led_blink(1);
            continue;
        }

        /* Solid yellow LED0 means the panel answered. */
        LATFbits.LATF3 = 0;

        {
            bool have_frame = false;
            bool shown_level = false;

            while (1) {
                bool level = ra3_high();

                LATAbits.LATA2 = level ? 1u : 0u;
                LATCbits.LATC2 = (gate_open() && level) ? 1u : 0u;

                if (!have_frame || (level != shown_level)) {
                    if (!show_link(&display, level)) {
                        break;
                    }
                    have_frame = true;
                    shown_level = level;
                }
            }
        }
    }
}
