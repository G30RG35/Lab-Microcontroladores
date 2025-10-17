/*
 * P01.c
 *
 * Created: 28/08/2025 11:13:15 a. m.
 * Author : Jorge
 */ 

#include <avr/io.h>
#define F_CPU 16000000UL //16 Mhz
#include <util/delay.h>

#define RETARDO 200

int main(void)
{
    // Configurar pines como salidas (PB0-PB4 como salidas)
    DDRB = 0b00011111;  // PB0, PB1, PB2, PB3, PB4 como salidas
    
    while (1)
    {
        // Movimiento de izquierda a derecha
        PORTB = 1 << 0;  // Encender PB0
        _delay_ms(RETARDO);
        
        PORTB = 1 << 1;  // Encender PB1
        _delay_ms(RETARDO);
        
        PORTB = 1 << 2;  // Encender PB2
        _delay_ms(RETARDO);
        
        PORTB = 1 << 3;  // Encender PB3
        _delay_ms(RETARDO);
        
        PORTB = 1 << 4;  // Encender PB4
        _delay_ms(RETARDO);
        
        // Movimiento de derecha a izquierda
        PORTB = 1 << 3;  // Encender PB3
        _delay_ms(RETARDO);
        
        PORTB = 1 << 2;  // Encender PB2
        _delay_ms(RETARDO);
        
        PORTB = 1 << 1;  // Encender PB1
        _delay_ms(RETARDO);
        
        PORTB = 1 << 0;  // Encender PB0
        _delay_ms(RETARDO);

    }
}
