#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "lcd.h"  // Make sure lcd.h is configured for PORTD

// Roll Number
char roll[] = "24-ES-52";

// Keypad mapping
char keys[4][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'},
    {'*','0','#'}
};

// Initialize keypad
void keypad_init()
{
    DDRC = 0xF0;      // PC4-PC6 outputs (columns), PC0-PC3 inputs (rows)
    PORTC = 0x0F;     // Enable internal pull-ups on rows (PC0-PC3)
}

// Scan keypad and return pressed key
char keypad_scan()
{
    for(uint8_t col=0; col<3; col++)
    {
        PORTC |= 0xF0;                 // Set all columns HIGH
        PORTC &= ~(1 << (col+4));      // Pull current column LOW
        _delay_ms(5);

        for(uint8_t row=0; row<4; row++)
        {
            if(!(PINC & (1 << row)))   // If row pin is LOW ? key pressed
            {
                while(!(PINC & (1 << row))); // Wait until release
                return keys[row][col];
            }
        }
    }
    return 0; // No key pressed
}

int main(void)
{
    lcd_init();       // LCD on PORTD
    keypad_init();

    // Display Roll Number on first row
    lcd_gotoxy(3,0);
    lcd_string(roll);

    while(1)
    {
        char key = keypad_scan();
        if(key)
        {
            lcd_gotoxy(0,1);           // Move to second row
            lcd_string("KEY PRESSED IS ");
            lcd_data(key);             // Show the key pressed
        }
    }
}