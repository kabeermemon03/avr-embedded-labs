#define F_CPU 8000000UL
#include <avr/io.h>
#include "lcd.h"
#include <util/delay.h>

int main(void)
{
	lcd_init();

	char name[] = "Azeem";
	char roll[] = "24ES120";

	while(1)
	{
		lcd_cmd(0x01);   // Clear LCD

		// Display Name one by one
		lcd_gotoxy(3,0); // Row 0, column 3
		for(int i=0; name[i] != '\0'; i++)
		{
			lcd_data(name[i]);
			_delay_ms(100);   // Delay between letters
		}

		// Display Roll Number one by one
		lcd_gotoxy(2,1); // Row 1, column 2
		for(int i=0; roll[i] != '\0'; i++)
		{
			lcd_data(roll[i]);
			_delay_ms(300);   // Delay between letters
		}

		_delay_ms(1000);     // Pause before clearing and repeating
	}
}