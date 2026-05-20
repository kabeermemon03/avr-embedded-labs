#ifndef LCD_H
#define LCD_H

#include <avr/io.h>
#include <util/delay.h>

// **Configure LCD Port**
#define LCD_PORT PORTD
#define LCD_DDR  DDRD
#define LCD_PIN  PIND

#define RS 0  // PD0
#define EN 1  // PD1

// 4-bit mode helper macros
#define LCD_CMD 0
#define LCD_DATA 1

// Function Prototypes
void lcd_init(void);
void lcd_cmd(unsigned char cmd);
void lcd_data(unsigned char data);
void lcd_string(char *str);
void lcd_gotoxy(unsigned char x, unsigned char y);

// Internal helper functions
static void lcd_nibble_write(unsigned char nibble, unsigned char rs);
static void lcd_pulse_enable(void);

// -----------------------------------------------------------------------
// Functions
// -----------------------------------------------------------------------

static void lcd_nibble_write(unsigned char nibble, unsigned char rs)
{
    if(rs)
        LCD_PORT |= (1 << RS);
    else
        LCD_PORT &= ~(1 << RS);

    // Clear data pins PD4–PD7
    LCD_PORT &= 0x0F;

    // Put high nibble on PD4–PD7
    LCD_PORT |= (nibble & 0xF0);

    lcd_pulse_enable();
}

static void lcd_pulse_enable(void)
{
    LCD_PORT |= (1 << EN);
    _delay_us(1);
    LCD_PORT &= ~(1 << EN);
    _delay_us(100);
}

void lcd_cmd(unsigned char cmd)
{
    lcd_nibble_write(cmd & 0xF0, LCD_CMD);       // High nibble
    lcd_nibble_write((cmd << 4) & 0xF0, LCD_CMD); // Low nibble
    _delay_ms(2);
}

void lcd_data(unsigned char data)
{
    lcd_nibble_write(data & 0xF0, LCD_DATA);
    lcd_nibble_write((data << 4) & 0xF0, LCD_DATA);
    _delay_us(100);
}

void lcd_string(char *str)
{
    while(*str)
    {
        lcd_data(*str++);
    }
}

void lcd_gotoxy(unsigned char x, unsigned char y)
{
    unsigned char address;
    if(y == 0)
        address = 0x80 + x; // First row
    else
        address = 0xC0 + x; // Second row
    lcd_cmd(address);
}

void lcd_init(void)
{
    LCD_DDR |= 0xF3;  // PD0, PD1, PD4–PD7 as output
    _delay_ms(20);

    lcd_cmd(0x02);   // Initialize LCD in 4-bit mode
    lcd_cmd(0x28);   // 2 lines, 5x8 font
    lcd_cmd(0x0C);   // Display ON, cursor OFF
    lcd_cmd(0x06);   // Auto-increment cursor
    lcd_cmd(0x01);   // Clear display
    _delay_ms(2);
}

#endif