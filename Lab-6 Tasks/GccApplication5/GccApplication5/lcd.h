#ifndef LCD_H_
#define LCD_H_

#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>

#define RS PA0
#define EN PA1

void lcd_cmd(unsigned char cmd)
{
	PORTA = (PORTA & 0x0F) | (cmd & 0xF0);
	PORTA &= ~(1<<RS);
	PORTA |= (1<<EN);
	_delay_ms(2);
	PORTA &= ~(1<<EN);

	PORTA = (PORTA & 0x0F) | (cmd<<4);
	PORTA |= (1<<EN);
	_delay_ms(2);
	PORTA &= ~(1<<EN);
}

void lcd_data(unsigned char data)
{
	PORTA = (PORTA & 0x0F) | (data & 0xF0);
	PORTA |= (1<<RS);
	PORTA |= (1<<EN);
	_delay_ms(2);
	PORTA &= ~(1<<EN);

	PORTA = (PORTA & 0x0F) | (data<<4);
	PORTA |= (1<<EN);
	_delay_ms(2);
	PORTA &= ~(1<<EN);
}

void lcd_init()
{
	DDRA = 0xFF;
	_delay_ms(20);
	lcd_cmd(0x02);
	lcd_cmd(0x28);
	lcd_cmd(0x0C);
	lcd_cmd(0x06);
	lcd_cmd(0x01);
}

void lcd_string(char *str)
{
	while(*str)
	lcd_data(*str++);
}

void lcd_gotoxy(int x, int y)
{
	if(y==0)
	lcd_cmd(0x80 + x);
	else
	lcd_cmd(0xC0 + x);
}

#endif