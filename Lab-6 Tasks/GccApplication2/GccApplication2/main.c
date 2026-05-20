#define F_CPU 8000000UL
#include <avr/io.h>
#include "lcd.h"

// Manual 1-second delay functionvoid delay_1s()
{
	for (long i = 0; i < 8000; i++)  // outer loop
	{
		for (int j = 0; j < 10; j++)  // inner loop
		{
			asm("nop");  // do nothing, just burn time
		}
	}
}

int main(void)
{
	lcd_init();

	while(1)
	{
		// Show text
		lcd_cmd(0x01);         // Clear LCD
		lcd_gotoxy(3,0);
		lcd_string("Azeem");
		lcd_gotoxy(2,1);
		lcd_string("24ES120");
		delay_1s();             // Wait 1 second

		// Hide text
		lcd_cmd(0x01);         // Clear LCD
		delay_1s();             // Wait 1 second
	}
}
