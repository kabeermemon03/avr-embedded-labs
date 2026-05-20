#define F_CPU 8000000UL
#include <avr/io.h>
#include "lcd.h"

// Short delay for scrolling
void delay_scroll()
{
    for(long i=0; i<3000; i++)
        for(int j=0; j<10; j++)
            asm("nop");
}

int main(void)
{
    lcd_init();

    // Write the text initially at center
    lcd_cmd(0x01);          // Clear LCD
    lcd_gotoxy(3,0);
    lcd_string("Kabeer");
    lcd_gotoxy(2,1);
    lcd_string("24ES52");

    while(1)
    {
        // --- Scroll LEFT until completely disappeared ---
        for(int i=0; i<16; i++)   // 16 steps enough to move text out of display
        {
            lcd_cmd(0x18);        // Shift display left
            delay_scroll();
        }

        delay_scroll();            // Pause when disappeared

        // --- Scroll RIGHT until completely disappeared on left ---
        for(int i=0; i<16; i++)
        {
            lcd_cmd(0x1C);        // Shift display right
            delay_scroll();
        }

        delay_scroll();            // Pause when disappeared
    }
}