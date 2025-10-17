Practica 4 - Practica4

Descripción de la práctica: Contador hexadecimal con control de modo y pausa

En esta práctica, los estudiantes desarrollarán un contador automático que puede contar en forma ascendente o descendente en formato hexadecimal (0 a F), que se mostrará en un display de 7 segmentos.

Funcionamiento principal:
- El contador avanza con una frecuencia de 0.5 segundos entre incrementos.
- Cuando llega al valor F, se reinicia automáticamente a 0 y continúa el ciclo.

Controles (dos botones):

1. Botón de "modo": controla la dirección del conteo.
	- Si no está presionado (0): el contador avanza ascendentemente (0 → F).
	- Si está presionado (1): el contador avanza descendentemente (F → 0).

2. Botón de "pausa": permite detener temporalmente el contador en el valor actual mostrado.
	- Mientras el botón de pausa esté presionado (1), el contador permanece detenido.
	- Al soltarlo, el contador reanuda desde el valor mostrado, en la dirección seleccionada por el botón de modo.

Comportamiento resumido:

| PAUSA | MODO | DISPLAY |
| ---: | :---: | :--- |
| 0 | 0 | Conteo ascendente |
| 0 | 1 | Conteo descendente |
| 1 | X | Pausa en el valor actual |

Notas de implementación y recomendaciones:
- Leer los botones con antirrebote para evitar lecturas erráticas.
- Usar una función o tabla de conversión para mapear valores hexadecimales (0x0..0xF) al patrón de segmentos del display.
- Usar un temporizador/hardware o un delay fiable para cumplir el periodo de 0.5 s entre cambios.
- Considerar la configuración de pull-ups internos o resistencias externas según el diseño de la placa.

Contenido:
- `main.c`: implementación del contador hexadecimal y control por botones.