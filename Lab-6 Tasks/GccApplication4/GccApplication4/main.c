#define F_CPU 8000000UL
#include <avr/io.h>
#include "lcd.h"

// Manual 1-second delay
void delay_1s()
{
	for(long i=0; i<8000; i++)
	for(int j=0; j<10; j++)
	asm("nop");
}

int main(void)
{
	lcd_init();

	// Display Name permanently
	lcd_cmd(0x01);         // Clear LCD
	lcd_gotoxy(3,0);       // Row 0, column 3
	lcd_string("Azeem");

	while(1)
	{
		// --- Show Roll Number ---
		lcd_gotoxy(2,1);   // Row 1, column 2
		lcd_string("24ES120");
		delay_1s();

		// --- Hide Roll Number ---
		lcd_gotoxy(2,1);   // Same position
		lcd_string("          ");  // Overwrite with spaces
		delay_1s();
	}
}