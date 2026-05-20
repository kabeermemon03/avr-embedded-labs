#include <avr/io.h>

int main(void)
{
    DDRA = 0x00;    // PORTA input
    PORTA = 0x00;   // No pull-up

    DDRB = 0xFF;    // PORTB output

    while(1)
    {
        unsigned char data;

        data = PINA & 0x0F;   // Read lower nibble (PA0-PA3)
        data = data << 4;     // Shift to upper nibble

        PORTB = data;         // Output to LEDs
    }
}