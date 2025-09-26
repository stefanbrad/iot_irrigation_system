/*
 * proiect_de.c
 *
 * Created: 1/3/2025 7:25:46 PM
 * Author : Stefan
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "display.h"
  
#define BUTTON_PIN PB6 
uint16_t adc_value6 = 0;
uint16_t adc_value7 = 0;
uint8_t temperatura = 0;
uint8_t nivel_umiditate = 0;

// UART setup
void UART_init(unsigned int ubrr) {
	UBRRH = (unsigned char)(ubrr>>8);
	UBRRL = (unsigned char)ubrr;
	UCSRB = (1<<RXEN)|(1<<TXEN);
	UCSRC = (1<<URSEL)|(3<<UCSZ0);
}

void UART_transmit(unsigned char data) {
	while (!(UCSRA & (1<<UDRE)));
	UDR = data;
}

void UART_print(char* str) {
	while (*str) UART_transmit(*str++);
}

void UART_println(char* str) {
	UART_print(str);
	UART_transmit('\r');
	UART_transmit('\n');
}


void init_ADC(){
	ADMUX = 0b01000000;
	ADCSRA= 0b10000111;
}

uint16_t adc_l, adc_h, adc;
uint16_t readADC (uint8_t ch){
	ADMUX  &= 0b11100000;
	ADMUX  |= ch;
	ADCSRA |= (1<<6);
	while(ADCSRA & (1<<6));  
	adc_l = ADCL;
	adc_h = ADCH;
	return ((adc_h << 8) | adc_l);
}

void PWM_Init_T0() {
	DDRB |= (1 << 3);
	TCCR0 |= 0b01101010;
	OCR0 = 0;          
}

//uint8_t starePB6=0;

void PWM_Init_T2() {
	DDRD |= (1 << 7); 
	TCCR2 |= 0b01101010;
	OCR2 = 0; 
}

void timer1_init() {
	TCCR1B |= 0b00001011; 
	OCR1A = 124; 
	TIMSK |= (1 << OCIE1A); 
}

ISR(TIMER1_COMPA_vect) {
	
	adc_value6 = readADC(6);
	adc_value7 = readADC(7);
	
}

int main(void)
{
	UART_init(51);
	init_ADC();      
	PWM_Init_T0();
	PWM_Init_T2(); 
	timer1_init();     
	DDRC = 0xFF;    
	DDRB &= ~(1 << 6); 
	PORTB |= (1 << 6); 
	
	sei();

	char buffer[32];
	
	while (1) {
		
		uint8_t temperatura = (adc_value6 * 5.0 / 1023.0) * 100; 
		uint8_t nivel_umiditate = (adc_value7 * 5.0 / 1023.0) * 100; 
		
			/*if (PINB & (1 << 6)) {
				if (starePB6 == 0) 
						starePB6 = 1; 
			
					}else {
						starePB6 = 0;
					}
			*/			
			
			//if (starePB6) {
			   display(1, temperatura / 10); 
			  _delay_ms(5);
			   display(2, temperatura % 10); 
			  _delay_ms(5);
			//}
			//else {
			display(3, nivel_umiditate / 10); 
			_delay_ms(5);
			display(4, nivel_umiditate % 10); 
			_delay_ms(5);
			//}
		
			

		if (nivel_umiditate < 40) {
			OCR0 = 255;  
			} else if (nivel_umiditate < 70) {
			OCR0 = 128;  
			} else {
			OCR0 = 0; 
		}
		
		if (temperatura<30) {
			OCR2 = 255;
		}
		else {
			OCR2 = 0;
		}
		
		sprintf(buffer, "T:%d;H:%d", temperatura, nivel_umiditate);
		UART_println(buffer);
		
	}
	return 0;
}
