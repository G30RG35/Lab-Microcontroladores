#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdbool.h>

// --- Botones ---
#define BTN_UP   PB5  // D13 ? Incrementar
#define BTN_DOWN PB4  // D12 ? Decrementar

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
	DISPLAY_DDRX |= 0b11111110;       // PD1âPD7 como salida
	DISPLAY_PORTX |= 0b11111110;      // Apagar todos los segmentos (ânodo comân)
	DDRB &= ~((1<<BTN_UP) | (1<<BTN_DOWN)); // Entradas
	// Pull-down externo: no se configura PORTB
}

// --- Apagar todos los segmentos ---
void limpiar_display(void)
{
	DISPLAY_PORTX |= (1<<DISPLAY_SEGA)|(1<<DISPLAY_SEGB)|(1<<DISPLAY_SEGC)|
	(1<<DISPLAY_SEGD)|(1<<DISPLAY_SEGE)|(1<<DISPLAY_SEGF)|
	(1<<DISPLAY_SEGG);
}

// --- Mostrar dÃ­gito decimal (0â9) ---
void mostrar_decimal(uint8_t valor)
{
	if (valor > 9) return;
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
	}
}

// --- Lectura de botones (pull-down: presionado = HIGH) ---
bool boton_up(void)   { return (PINB & (1<<BTN_UP)); }
bool boton_down(void) { return (PINB & (1<<BTN_DOWN)); }

// --- Programa principal ---
int main(void)
{
	setup_pines();
	uint8_t contador = 0;
	bool down_anterior = false;

	mostrar_decimal(contador);

	while (1)
	{
		// --- BotÃ³n UP con antirrebote por delay ---	|
		if (boton_up() && contador < 9) {
			contador++;
			mostrar_decimal(contador);
			_delay_ms(200); // antirrebote por retardo
		}

		// --- BotÃ³n DOWN con antirrebote lÃ3gico ---
		bool down_actual = boton_down();
		if (!down_anterior && down_actual && contador > 0) {
			contador--;
			mostrar_decimal(contador);
			// sin delay: antirrebote
		}
		down_anterior = down_actual;
	}
}
