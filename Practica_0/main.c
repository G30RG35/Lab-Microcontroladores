/*
 * E0_MyMP.c
 *
 * Created: 21/08/2025 11:13:15 a. m.
 *
 */ 

#include <avr/io.h>

int main(void)
{
	// Configurar pines como salidas (1 = output, 0 = input)
	// PB5 (pin 13), PC1 (pin A1), PD2 (pin 2)
	DDRB = 0b00100000;  // PB5 como salida
	DDRC = 0b00000010;  // PC1 como salida
	DDRD = 0b00000100;  // PD2 como salida
	
	while (1)
	{
		// Encender los LEDs (1 = HIGH, 0 = LOW)
		PORTB = 0b00100000;  // PB5 en HIGH
		PORTC = 0b00000010;  // PC1 en HIGH
		PORTD = 0b00000100;  // PD2 en HIGH
	}
}
