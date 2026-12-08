
#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include "lcd.h"

void ADC_Init(void)
{
	ADMUX = (1 << REFS0); // AVCC and ADC0
	ADCSRA = (1 << ADEN) | (1 << ADPS1) | (1 << ADPS0); // perscaler = 8
}

uint16_t ADC_Read(uint8_t ch)
{
	ADMUX = (ADMUX & 0xF8) | (ch & 0x07);
	ADCSRA |= (1 << ADSC);
	while(ADCSRA & (1<<ADSC));
	
	return ADC;
}

int main(void)
{
	uint16_t adc_val;
	float temp_c;
	char buf[16]; 
	
	LCD_Init();
	ADC_Init();
	
	LCD_String("LM32 Ready");
	_delay_ms(1000);
	LCD_Clear();
    
    while (1) 
    {
		adc_val = ADC_Read(0);
		 temp_c = (adc_val * 500.0f)/1024.0f;
		 
		 LCD_SetCursor(0,0);
		 LCD_String("Temp: ");
		 snprintf(buf, sizeof(buf), "%.1f C  ", temp_c);
		 LCD_SetCursor(0, 6);
		 LCD_String(buf);

		 _delay_ms(500);
		 
		 
		 
    }
}

