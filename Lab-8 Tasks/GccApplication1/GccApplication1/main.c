#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#define ROLL_DELAY 200  // Delay in milliseconds
#define BLINK_DELAY 300 // Delay for blinking LEDs

volatile uint8_t operation_flag = 0; // 0: Operation1, 1: Operation2

// Last digit of roll number 24ES52 ? 2
#define X 0

// Interrupt Service Routine for INT1
ISR(INT1_vect) {
	operation_flag = 1; // Trigger Operation 2
}

void operation1() {
	// Roll LEDs forward
	for (uint8_t i = 0; i < 8; i++) {
		PORTA = (1 << i);
		_delay_ms(ROLL_DELAY);
		if (operation_flag) return; // Pause if interrupt occurred
	}
	// Roll LEDs backward
	for (int8_t i = 6; i >= 1; i--) {
		PORTA = (1 << i);
		_delay_ms(ROLL_DELAY);
		if (operation_flag) return; // Pause if interrupt occurred
	}
}

void operation2() {
	for (uint8_t i = 0; i < X; i++) {
		PORTA = 0xFF; // All LEDs ON
		_delay_ms(BLINK_DELAY);
		PORTA = 0x00; // All LEDs OFF
		_delay_ms(BLINK_DELAY);
	}
	operation_flag = 0; // Resume Operation1
}

int main(void) {
	DDRA = 0xFF; // Set PORTA as output (LEDs)
	PORTA = 0x00; // Initially OFF

	// Configure INT1
	DDRD &= ~(1 << PD3); // Set PD3 as input
	PORTD |= (1 << PD3); // Enable pull-up resistor

	MCUCR |= (1 << ISC11); // ISC11 = 1, ISC10 = 0 ? Falling edge triggers INT1
	GICR |= (1 << INT1);   // Enable INT1
	sei();                  // Enable global interrupts

	while (1) {
		if (operation_flag == 0) {
			operation1(); // Execute rolling LEDs
			} else {
			operation2(); // Execute blinking LEDs
		}
	}
}