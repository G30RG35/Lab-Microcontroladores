#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdbool.h>

// --- Botones ---
#define BTN_PAUSA PB5  // D13
#define BTN_MODO  PB4  // D12

// --- Display en PD1âPD7 (âNODO COMâN) ---
#define DISPLAY_DDRX  DDRD
#define DISPLAY_PORTX PORTD

#define DISPLAY_SEGA  PD7
#define DISPLAY_SEGB  PD6
#define DISPLAY_SEGC  PD5
#define DISPLAY_SEGD  PD4
#define DISPLAY_SEGE  PD3
#define DISPLAY_SEGF  PD2
#define DISPLAY_SEGG  PD1

// --- InicializaciÃ³n de pines ---
void setup_pines(void)
{
	DISPLAY_DDRX |= 0b11111110; // PD1âPD7 como salida
	DISPLAY_PORTX |= 0b11111110; // Apagar todos los segmentos (ânodo comân)
	DDRB &= ~((1<<BTN_PAUSA) | (1<<BTN_MODO)); // Entradas
	// Pull-down externo: no necesitamos configurar nada mÃ¡s
}

// --- Apagar todos los segmentos ---
void limpiar_display(void)
{
	DISPLAY_PORTX |= (1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGB)|(1<<DISPLAY_SEGC)|
	(1<<DISPLAY_SEGD)|(1<<DISPLAY_SEGE)|(1<<DISPLAY_SEGF)|
	(1<<DISPLAY_SEGG);
}

// --- Mostrar dÃ­gito hexadecimal (0-F) ---
void mostrar_hex(uint8_t valor)
{
	if (valor > 15) return;
	limpiar_display();

	switch(valor)
	{
		case 0: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGB)|(1<<DISPLAY_SEGC)|
		(1<<DISPLAY_SEGD)|(1<<DISPLAY_SEGE)|(1<<DISPLAY_SEGF)); break;
		case 1: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGB)|(1<<DISPLAY_SEGC)); break;
		case 2: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGB)|(1<<DISPLAY_SEGG)|
		(1<<DISPLAY_SEGE)|(1<<DISPLAY_SEGD)); break;
		case 3: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGB)|(1<<DISPLAY_SEGC)|
		(1<<DISPLAY_SEGD)|(1<<DISPLAY_SEGG)); break;
		case 4: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGB)|(1<<DISPLAY_SEGC)|(1<<DISPLAY_SEGF)|
		(1<<DISPLAY_SEGG)); break;
		case 5: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGC)|(1<<DISPLAY_SEGD)|
		(1<<DISPLAY_SEGF)|(1<<DISPLAY_SEGG)); break;
		case 6: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGC)|(1<<DISPLAY_SEGD)|
		(1<<DISPLAY_SEGE)|(1<<DISPLAY_SEGF)|(1<<DISPLAY_SEGG)); break;
		case 7: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGB)|(1<<DISPLAY_SEGC)); break;
		case 8: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGB)|(1<<DISPLAY_SEGC)|
		(1<<DISPLAY_SEGD)|(1<<DISPLAY_SEGE)|(1<<DISPLAY_SEGF)|
		(1<<DISPLAY_SEGG)); break;
		case 9: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGB)|(1<<DISPLAY_SEGC)|
		(1<<DISPLAY_SEGD)|(1<<DISPLAY_SEGF)|(1<<DISPLAY_SEGG)); break;
		case 10: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGB)|(1<<DISPLAY_SEGC)|
		(1<<DISPLAY_SEGE)|(1<<DISPLAY_SEGF)|(1<<DISPLAY_SEGG)); break;
		case 11: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGC)|(1<<DISPLAY_SEGD)|(1<<DISPLAY_SEGE)|
		(1<<DISPLAY_SEGF)|(1<<DISPLAY_SEGG)); break;
		case 12: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGD)|(1<<DISPLAY_SEGE)|
		(1<<DISPLAY_SEGF)); break;
		case 13: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGB)|(1<<DISPLAY_SEGC)|(1<<DISPLAY_SEGD)|
		(1<<DISPLAY_SEGE)|(1<<DISPLAY_SEGG)); break;
		case 14: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGD)|(1<<DISPLAY_SEGE)|
		(1<<DISPLAY_SEGF)|(1<<DISPLAY_SEGG)); break;
		case 15: DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGE)|(1<<DISPLAY_SEGF)|
		(1<<DISPLAY_SEGG)); break;
	}
}

// --- Lectura de botones (pull-down: presionado = HIGH) ---
bool pausa_activa(void) { return (PINB & (1<<BTN_PAUSA)); }
bool modo_ascendente(void) { return !(PINB & (1<<BTN_MODO)); } // ? corregido aquÃ­

// --- Programa principal ---
int main(void)
{
	setup_pines();
	uint8_t contador = 0;

	mostrar_hex(contador);
	_delay_ms(500);

	while (1)
	{
		bool pausa_actual = pausa_activa();
		bool modo_actual = modo_ascendente();

		// --- PAUSA: detener mientras se presione ---
		if (!pausa_actual)
		{
			// Contador activo
			if (modo_actual) { // Ascendente mientras se presiona MODO
				contador = (contador >= 15) ? 0 : contador + 1;

				} else { // Descendente por defecto si MODO no presionado
									contador = (contador == 0) ? 15 : contador - 1;

			}
		}

		mostrar_hex(contador);
		_delay_ms(500);
	}
}
