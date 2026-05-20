#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>

// LCD pins
#define RS PB0
#define EN PB1

// -------- LCD FUNCTIONS --------

void lcd_pulse()
{
	PORTB |= (1<<EN);
	_delay_us(1);
	PORTB &= ~(1<<EN);
	_delay_us(100);
}

void lcd_cmd(unsigned char cmd)
{
	PORTB = (PORTB & 0x0F) | (cmd & 0xF0);
	PORTB &= ~(1<<RS);
	lcd_pulse();

	PORTB = (PORTB & 0x0F) | (cmd << 4);
	lcd_pulse();
}

void lcd_data(unsigned char data)
{
	PORTB = (PORTB & 0x0F) | (data & 0xF0);
	PORTB |= (1<<RS);
	lcd_pulse();

	PORTB = (PORTB & 0x0F) | (data << 4);
	lcd_pulse();
}

void lcd_init()
{
	DDRB = 0xFF;
	_delay_ms(20);

	lcd_cmd(0x02); // 4-bit mode
	lcd_cmd(0x28); // 2-line
	lcd_cmd(0x0C); // display ON
	lcd_cmd(0x06); // cursor move
	lcd_cmd(0x01); // clear
}

void lcd_print(char *str)
{
	while(*str)
	lcd_data(*str++);
}

void lcd_num(int num)
{
	char buffer[10];
	itoa(num, buffer, 10);
	lcd_print(buffer);
}

void lcd_clear()
{
	lcd_cmd(0x01);
}

void lcd_second_line()
{
	lcd_cmd(0xC0);
}

// -------- KEYPAD FUNCTION --------

char keypad_getkey()
{
	char keys[4][4] = {
		{'7','8','9','/'},
		{'4','5','6','*'},
		{'1','2','3','-'},
		{'C','0','=','+'}
	};

	DDRD = 0x0F;     // Rows output, Columns input
	PORTD = 0xFF;    // Pull-ups ON

	for(int r=0; r<4; r++)
	{
		PORTD = ~(1<<r);

		for(int c=0; c<4; c++)
		{
			if(!(PIND & (1<<(c+4))))
			{
				_delay_ms(20); // small debounce

				// Wait until key released
				while(!(PIND & (1<<(c+4))));

				return keys[r][c];
			}
		}
	}
	return 0;
}

// -------- MAIN PROGRAM --------

int main(void)
{
	lcd_init();

	int num1 = 0, num2 = 0, result = 0;
	char op = 0;
	int stage = 0; // 0=num1, 1=operator, 2=num2

	while(1)
	{
		char key = keypad_getkey();

		if(key)
		{
			// Numbers
			if(key >= '0' && key <= '9')
			{
				if(stage == 0)
				{
					num1 = num1 * 10 + (key - '0');
					lcd_data(key);
				}
				else
				{
					num2 = num2 * 10 + (key - '0');
					lcd_data(key);
				}
			}

			// Operators
			else if(key=='+' || key=='-' || key=='*')
			{
				op = key;
				stage = 1;
				lcd_data(key);
			}

			// Equal
			else if(key == '=')
			{
				if(op == '+') result = num1 + num2;
				else if(op == '-') result = num1 - num2;
				else if(op == '*') result = num1 * num2;

				lcd_second_line();
				lcd_num(result);
			}

			// Clear
			else if(key == 'C')
			{
				num1 = num2 = result = 0;
				stage = 0;
				op = 0;
				lcd_clear();
			}
		}
	}
}