#include <avr/io.h>
#include <util/delay.h>

#define F_CPU 8000000UL

int main()
{
    UBRRL = 0x33;
    UCSRB = 0x18;
    UCSRC = 0x86;

    while (1)
    {
        // roll number "24ES52"
        char roll_number[] = "24ES52";
        for (int i = 0; i < 6; i++)
        {
            while (!(UCSRA & (1 << UDRE)));
            UDR = roll_number[i];
        }

        _delay_ms(1000);
    }

    return 0;
}