#include <avr/io.h>

int main(void)
{
    DDRD = 0x00;
DDRB = 0xFF;

while(1)
{
    PORTB = PIND;
}
}