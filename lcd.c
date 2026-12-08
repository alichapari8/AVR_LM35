
#include "lcd.h"

static void LCD_PulseEnable(void) {
	LCD_CTRL_PORT |= (1 << LCD_EN);
	_delay_us(1);
	LCD_CTRL_PORT &= ~(1 << LCD_EN);
	_delay_us(100);
}

static void LCD_WriteNibble(uint8_t nibble) {
	
	LCD_DATA_PORT &= ~((1 << LCD_D4) | (1 << LCD_D5) | (1 << LCD_D6) | (1 << LCD_D7));

	
	if (nibble & 0x01) LCD_DATA_PORT |= (1 << LCD_D4);
	if (nibble & 0x02) LCD_DATA_PORT |= (1 << LCD_D5);
	if (nibble & 0x04) LCD_DATA_PORT |= (1 << LCD_D6);
	if (nibble & 0x08) LCD_DATA_PORT |= (1 << LCD_D7);

	LCD_PulseEnable();
}

void LCD_Command(uint8_t cmd) {
	LCD_CTRL_PORT &= ~(1 << LCD_RS);
	LCD_WriteNibble(cmd >> 4);
	LCD_WriteNibble(cmd & 0x0F);
	_delay_ms(2);
}

void LCD_Char(char data) {
	LCD_CTRL_PORT |= (1 << LCD_RS);
	LCD_WriteNibble((uint8_t)data >> 4);
	LCD_WriteNibble((uint8_t)data & 0x0F);
	_delay_us(100);
}

void LCD_Init(void) {
	//  ‰Ÿ?„ ÃÂ  Å?‰ùÂ«? ò‰ —· Ê œ? « »Â ’Ê—  Œ—ÊÃ?
	LCD_CTRL_DDR |= (1 << LCD_RS) | (1 << LCD_EN);
	LCD_DATA_DDR |= (1 << LCD_D4) | (1 << LCD_D5) | (1 << LCD_D6) | (1 << LCD_D7);

	LCD_CTRL_PORT &= ~((1 << LCD_RS) | (1 << LCD_EN));
	_delay_ms(20);

	
	LCD_WriteNibble(0x03);
	_delay_ms(5);
	LCD_WriteNibble(0x03);
	_delay_us(150);
	LCD_WriteNibble(0x03);
	_delay_us(150);
	LCD_WriteNibble(0x02);

	LCD_Command(0x28);
	LCD_Command(0x0C);
	LCD_Command(0x06);
	LCD_Command(0x01);
	_delay_ms(2);
}

void LCD_Clear(void) {
	LCD_Command(0x01);
	_delay_ms(2);
}

void LCD_String(const char *str) {
	while (*str) {
		LCD_Char(*str++);
	}
}

void LCD_SetCursor(uint8_t row, uint8_t col) {
	uint8_t row_offsets[] = {0x80, 0xC0};
	if (row > 1) row = 1;
	LCD_Command(row_offsets[row] + col);
}