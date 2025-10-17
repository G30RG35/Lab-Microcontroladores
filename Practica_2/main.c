#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>


//Entradas
#define BOTONES_DDRX  DDRB
#define BOTONES_PORTX PORTB
#define BOTONES_PINX  PINB
#define BOTON_1       PINB2
#define BOTON_2       PINB3
#define BOTON_3       PINB4
//76543210
//Macro               0bXXXXXXXX   &  0b00000100 = 0b00000X00
#define BOTON_1_PRESS BOTONES_PINX & (1<<BOTON_1)
#define BOTON_2_PRESS BOTONES_PINX & (1<<BOTON_2)
#define BOTON_3_PRESS BOTONES_PINX & (1<<BOTON_3)

//Salidas
#define DISPLAY_DDRX  DDRD
#define DISPLAY_PORTX PORTD
#define DISPLAY_SEGA  PORTD7
#define DISPLAY_SEGB  PORTD6
#define DISPLAY_SEGC  PORTD5
#define DISPLAY_SEGD  PORTD4
#define DISPLAY_SEGE  PORTD3
#define DISPLAY_SEGF  PORTD2
#define DISPLAY_SEGG  PORTD1

//Funciones
void botones_init(void);
void display_init(void);
void limpiar_display(void);

int main(void)
{
	botones_init();
	display_init();

	while (1)
	{
		limpiar_display();

		//0: 000
		if (!(BOTON_3_PRESS) && !(BOTON_2_PRESS) && !(BOTON_1_PRESS))
		{
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGA);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGB);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGC);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGD);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGE);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGF);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGG);
		}

		//1: 001
		if (!(BOTON_3_PRESS) && !(BOTON_2_PRESS) && (BOTON_1_PRESS))
		{
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGA);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGB);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGC);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGD);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGE);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGF);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGG);
		}

		//2: 010
		if (!(BOTON_3_PRESS) && (BOTON_2_PRESS) && !(BOTON_1_PRESS))
		{
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGA);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGB);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGC);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGD);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGE);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGF);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGG);
		}

		//3: 011
		if (!(BOTON_3_PRESS) && (BOTON_2_PRESS) && (BOTON_1_PRESS))
		{
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGA);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGB);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGC);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGD);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGE);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGF);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGG);
		}

		//4: 100
		if ((BOTON_3_PRESS) && !(BOTON_2_PRESS) && !(BOTON_1_PRESS))
		{
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGA);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGB);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGC);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGD);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGE);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGF);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGG);
		}

		//5: 101
		if ((BOTON_3_PRESS) && !(BOTON_2_PRESS) && (BOTON_1_PRESS))
		{
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGA);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGB);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGC);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGD);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGE);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGF);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGG);
		}

		//6: 110
		if ((BOTON_3_PRESS) && (BOTON_2_PRESS) && !(BOTON_1_PRESS))
		{
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGA);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGB);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGC);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGD);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGE);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGF);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGG);
		}

		//7: 111
		if ((BOTON_3_PRESS) && (BOTON_2_PRESS) && (BOTON_1_PRESS))
		{
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGA);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGB);
			DISPLAY_PORTX &= ~(1<<DISPLAY_SEGC);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGD);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGE);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGF);
			DISPLAY_PORTX |=  (1<<DISPLAY_SEGG);
		}

		_delay_ms(100); // Anti-rebote bÃ¡sico
	}
}

//Inicializa los pines de entrada
void botones_init(void)
{
	// 76543210 ? queremos que B2, B3 y B4 sean entradas (0)
	BOTONES_DDRX = BOTONES_DDRX & 0b11100011;
}

//Inicializa los pines de salida
void display_init(void)
{
	// 76543210 ? queremos que D1 a D7 sean salidas (1), D0 queda sin usar
	DISPLAY_DDRX |= 0b11111110;
}

//Apaga todos los segmentos del display
void limpiar_display(void)
{
	DISPLAY_PORTX &= ~((1<<DISPLAY_SEGA) | (1<<DISPLAY_SEGB) | (1<<DISPLAY_SEGC) |
	(1<<DISPLAY_SEGD) | (1<<DISPLAY_SEGE) | (1<<DISPLAY_SEGF) |
	(1<<DISPLAY_SEGG));
}
