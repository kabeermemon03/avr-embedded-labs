#include <avr/io.h>

#define THRESHOLD 120   // Your roll number

int main(void)
{
	DDRA &= ~(1<<3);    // PA3 input
	DDRB |= (1<<0)|(1<<1);  // PB0 = Heater, PB1 = Fan

	ADMUX = 0xE3;       // Internal 2.56V, Left adjust, ADC3
	ADCSRA = 0x87;      // Enable ADC, prescaler 128

	unsigned char temp;

	while(1)
	{
		// Start ADC
		ADCSRA |= (1<<ADSC);
		while((ADCSRA & (1<<ADIF)) == 0);

		temp = ADCH;      // Higher 8 bits

		ADCSRA |= (1<<ADIF);  // Clear flag

		// Compare with threshold
		if(temp > THRESHOLD) {
			PORTB = (1<<1);   // Fan ON, Heater OFF
			} else {
			PORTB = (1<<0);   // Heater ON, Fan OFF
		}
	}
}
