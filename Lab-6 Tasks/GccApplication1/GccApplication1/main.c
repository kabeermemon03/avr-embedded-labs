#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "lcd.h"

int main(void)
{
	lcd_init();

	lcd_gotoxy(5,0);
	lcd_string("Azeem");

	lcd_gotoxy(5,1);
	lcd_string("24ES120");

	while(1)
	{
	}
}
