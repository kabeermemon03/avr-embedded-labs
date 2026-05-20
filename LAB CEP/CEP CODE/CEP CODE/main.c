/*
================================================================================
PASSWORD DOOR LOCK SYSTEM
ATmega32 | 8MHz | Password: 1234
================================================================================
*/


#include <avr/io.h>                 // Contains register definitions for ATmega32
#include <util/delay.h>             // Contains delay functions (_delay_ms, _delay_us)


// ============ HARDWARE CONNECTIONS ============
// LCD: RS->PD5, EN->PD7, D4-D7->PC4-PC7
// LEDs: Green->PB0, Red->PB1, Buzzer->PB2
// Keypad: Rows PA0-PA3, Columns PA4-PA6

#define LCD_RS   PD5                // LCD Register Select pin
#define LCD_EN   PD7                // LCD Enable pin
#define LCD_DATA PORTC              // LCD data connected to PORTC (upper 4 bits)

#define GREEN    PB0                // Green LED ? success
#define RED      PB1                // Red LED ? failure
#define BUZZER   PB2                // Buzzer ? sound alert


// ============ VARIABLES ============
char password[4];      // Array to store 4-digit password entered by user
int pass_pos = 0;      // Index of current digit (0 ? 3)
int attempts = 0;      // Count how many wrong attempts user made
int locked = 0;        // Lock flag (1 = system locked, 0 = normal)
int mode = 0;          // Mode control (0 = welcome screen, 1 = password input)


// ============ LCD COMMAND FUNCTION ============
void LCD_Cmd(unsigned char cmd)
{
    PORTD &= ~(1 << LCD_RS);   // RS = 0 ? command mode (instruction)

    // Send HIGH 4 bits of command
    LCD_DATA = (LCD_DATA & 0x0F) | (cmd & 0xF0);  
    PORTD |= (1 << LCD_EN);    // Generate enable pulse
    _delay_us(1);
    PORTD &= ~(1 << LCD_EN);   // Disable pulse
    _delay_us(200);

    // Send LOW 4 bits of command
    LCD_DATA = (LCD_DATA & 0x0F) | ((cmd << 4) & 0xF0);
    PORTD |= (1 << LCD_EN);
    _delay_us(1);
    PORTD &= ~(1 << LCD_EN);

    _delay_ms(2);              // Wait for LCD to process command
}


// ============ LCD CHARACTER FUNCTION ============
void LCD_Char(unsigned char ch)
{
    PORTD |= (1 << LCD_RS);   // RS = 1 ? data mode (character)

    // Send HIGH nibble (upper 4 bits)
    LCD_DATA = (LCD_DATA & 0x0F) | (ch & 0xF0);
    PORTD |= (1 << LCD_EN);
    _delay_us(1);
    PORTD &= ~(1 << LCD_EN);
    _delay_us(200);

    // Send LOW nibble (lower 4 bits)
    LCD_DATA = (LCD_DATA & 0x0F) | ((ch << 4) & 0xF0);
    PORTD |= (1 << LCD_EN);
    _delay_us(1);
    PORTD &= ~(1 << LCD_EN);

    _delay_ms(2);              // Give LCD time to display character
}


// ============ PRINT STRING ============
void LCD_Print(char *str)
{
    while(*str)                // Loop until null character '\0'
        LCD_Char(*str++);      // Print one character and move pointer forward
}


// ============ LCD INITIALIZATION ============
void LCD_Init(void)
{
    _delay_ms(50);             // Wait for LCD to power ON

    LCD_Cmd(0x02);             // Set 4-bit mode
    LCD_Cmd(0x28);             // 2 lines, 5x7 matrix
    LCD_Cmd(0x0C);             // Display ON, cursor OFF
    LCD_Cmd(0x01);             // Clear screen
    _delay_ms(5);

    LCD_Cmd(0x06);             // Auto-increment cursor
}


// ============ CLEAR LCD ============
void LCD_Clear(void)
{
    LCD_Cmd(0x01);             // Clear display
    _delay_ms(10);
}


// ============ SET CURSOR POSITION ============
void LCD_Goto(char row, char col)
{
    if(row == 0)
        LCD_Cmd(0x80 + col);   // First row address
    else
        LCD_Cmd(0xC0 + col);   // Second row address
}


// ============ BUZZER CONTROL ============
void Buzzer_On(void)  
{ 
    PORTB |= (1 << BUZZER);    // Set buzzer pin HIGH ? ON
}

void Buzzer_Off(void) 
{ 
    PORTB &= ~(1 << BUZZER);   // Set buzzer pin LOW ? OFF
}


// Simple beep
void Buzzer_Beep(void)
{
    Buzzer_On();               // Turn ON buzzer
    _delay_ms(200);            // Wait 200 ms
    Buzzer_Off();              // Turn OFF
}


// Alarm sound (used when system locked)
void Buzzer_Alarm(void)
{
    for(int i = 0; i < 3; i++) // Repeat 3 times
    {
        Buzzer_On();
        _delay_ms(150);
        Buzzer_Off();
        _delay_ms(100);
    }
}


// ============ KEYPAD FUNCTION ============
char GetKey(void)
{
    // Principle:
    // Make one column LOW ? check all rows
    // If row becomes LOW ? key is pressed

    // ---- COLUMN 0 ----
    DDRA = 0x70;               // PA4–PA6 = output (columns), PA0–PA3 = input (rows)
    PORTA = 0xFF;              // Enable pull-up resistors
    PORTA &= ~(1 << 4);        // Make column 0 LOW
    _delay_us(50);

    // Check each row
    if((PINA & (1<<0))==0) { while((PINA & (1<<0))==0); return '1'; }
    if((PINA & (1<<1))==0) { while((PINA & (1<<1))==0); return '4'; }
    if((PINA & (1<<2))==0) { while((PINA & (1<<2))==0); return '7'; }
    if((PINA & (1<<3))==0) { while((PINA & (1<<3))==0); return '*'; }

    // ---- COLUMN 1 ----
    PORTA &= ~(1 << 5);        // Make column 1 LOW
    _delay_us(50);

    if((PINA & (1<<0))==0) { while((PINA & (1<<0))==0); return '2'; }
    if((PINA & (1<<1))==0) { while((PINA & (1<<1))==0); return '5'; }
    if((PINA & (1<<2))==0) { while((PINA & (1<<2))==0); return '8'; }
    if((PINA & (1<<3))==0) { while((PINA & (1<<3))==0); return '0'; }

    // ---- COLUMN 2 ----
    PORTA &= ~(1 << 6);        // Make column 2 LOW
    _delay_us(50);

    if((PINA & (1<<0))==0) { while((PINA & (1<<0))==0); return '3'; }
    if((PINA & (1<<1))==0) { while((PINA & (1<<1))==0); return '6'; }
    if((PINA & (1<<2))==0) { while((PINA & (1<<2))==0); return '9'; }
    if((PINA & (1<<3))==0) { while((PINA & (1<<3))==0); return '#'; }

    return 0;                  // No key pressed
}


// ============ DISPLAY FUNCTIONS ============
void ShowWelcome(void)
{
    LCD_Clear();
    LCD_Goto(0, 0); LCD_Print("Door Lock System");
    LCD_Goto(1, 0); LCD_Print("Enter Password:");
}

void ShowPasswordScreen(void)
{
    LCD_Clear();               // Blank screen
}

void ShowAsterisks(void)
{
    LCD_Goto(0, 0);

    // Clear entire row
    for(int i = 0; i < 16; i++) 
        LCD_Char(' ');

    // Show * instead of real password
    LCD_Goto(0, 6);            // Center position
    for(int i = 0; i < pass_pos; i++) 
        LCD_Char('*');
}

void ShowGranted(void)
{
    LCD_Clear();
    LCD_Goto(0, 0); LCD_Print("ACCESS GRANTED");
    LCD_Goto(1, 0); LCD_Print("Door Unlocked");
}

void ShowDenied(void)
{
    LCD_Clear();
    LCD_Goto(0, 0); LCD_Print("ACCESS DENIED");

    LCD_Goto(1, 0);
    if(attempts == 1) LCD_Print("Attempt 1/3");
    if(attempts == 2) LCD_Print("Attempt 2/3");
    if(attempts == 3) LCD_Print("Attempt 3/3");
}

void ShowLocked(void)
{
    LCD_Clear();
    LCD_Goto(0, 0); LCD_Print("SYSTEM LOCKED");
    LCD_Goto(1, 0); LCD_Print("Wait 30 sec");

    Buzzer_Alarm();           // Play alarm sound
}

void ResetPassword(void)
{
    for(int i = 0; i < 4; i++)
        password[i] = '\0';   // Clear stored password

    pass_pos = 0;             // Reset position
}


// ============ MAIN FUNCTION ============
int main(void)
{
    // Configure pins as OUTPUT
    DDRB |= (1 << GREEN) | (1 << RED) | (1 << BUZZER);
    DDRD |= (1 << LCD_RS) | (1 << LCD_EN);
    DDRC |= 0xF0;             // PC4–PC7 as output

    PORTC &= 0x0F;            // Clear upper bits

    LCD_Init();               // Initialize LCD
    ShowWelcome();            // Show welcome screen

    char key;

    while(1)                  // Infinite loop
    {
        // If system is locked
        if(locked)
        {
            ShowLocked();     
            _delay_ms(30000); // Wait 30 seconds

            // Reset system after timeout
            locked = 0;
            attempts = 0;
            ResetPassword();
            mode = 0;

            ShowWelcome();
            continue;
        }

        key = GetKey();       // Read keypad

        if(key != 0)          // If key pressed
        {
            if(key == '#')    // SUBMIT key
            {
                // Check correct password
                if(pass_pos == 4 &&
                   password[0]=='1' &&
                   password[1]=='2' &&
                   password[2]=='3' &&
                   password[3]=='4')
                {
                    // SUCCESS
                    PORTB |= (1 << GREEN);
                    ShowGranted();
                    _delay_ms(3000);
                    PORTB &= ~(1 << GREEN);

                    ResetPassword();
                    attempts = 0;
                    mode = 0;
                    ShowWelcome();
                }
                else
                {
                    // FAILURE
                    PORTB |= (1 << RED);
                    attempts++;

                    ShowDenied();
                    Buzzer_Beep();
                    _delay_ms(2000);

                    PORTB &= ~(1 << RED);

                    if(attempts >= 3) locked = 1;

                    ResetPassword();
                    mode = 0;
                    ShowWelcome();
                }
            }

            else if(key == '*')   // CLEAR key
            {
                ResetPassword();
                mode = 0;
                ShowWelcome();
            }

            else if(key >= '0' && key <= '9')   // Digit pressed
            {
                if(mode == 0)   // First digit pressed
                {
                    mode = 1;
                    ShowPasswordScreen();
                }

                if(pass_pos < 4)   // Store max 4 digits
                {
                    password[pass_pos++] = key;
                    ShowAsterisks();   // Show * instead of digits
                }
            }
        }

        _delay_ms(50);   // Small delay for stability
    }
}