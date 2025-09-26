/*
 * display.c
 *
 * Created: 10/23/2024 10:20:50 AM
 *  Author: Stefan
 */ 

#include "display.h"

void display(uint8_t p, uint8_t c)
{
	PORTA &= 0b11110000; 
	PORTC &= 0b00000000;
	
	switch(c)
	{
		case 0: PORTC |= 0b00111111;
		break;
		case 1: PORTC |= 0b00000110;
		break;
		case 2: PORTC |= 0b01011011;
		break;
		case 3: PORTC |= 0b01001111;
		break;
		case 4: PORTC |= 0b01100110;
		break;
		case 5: PORTC |= 0b01101101;
		break;
		case 6: PORTC |= 0b01111101;
		break;
		case 7: PORTC |= 0b00000111;
		break;
		case 8: PORTC |= 0b01111111;
		break;
		case 9: PORTC |= 0b01101111;
		break;
	}
	
	switch(p)
	{
		case 1: PORTA |= 1<<0;
		break;
		
		case 2: { PORTA |= 1<<1; 
				  PORTC |= 1<<7; }
		break; 
		
		case 3: PORTA |= 1<<2;
		break;
		
		case 4: PORTA |= 1<<3;
		break;
		
		
	}
	//_delay_ms(20);
	
}
