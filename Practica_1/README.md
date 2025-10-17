```markdown
Practica 1 - P01

Descripción de la práctica:

1. Selecciona dos pines de cada uno de los puertos B, C y D del microcontrolador (en total 6 pines). Declara cada uno de estos pines como salida y asígnales un valor en alto (HIGH) en el bucle principal para encender los LEDs conectados a ellos. Puedes organizar los seis LEDs en el formato que prefieras (en línea, matriz 3x2, etc.).

2. Antes de elegir los pines, revisa la hoja de datos (datasheet) de tu microcontrolador para identificar pines que estén reservados o multiplexados con funciones de hardware (por ejemplo: interfaces de comunicación, cristal, ADC, PWM, etc.). Evita usar pines que puedan interferir con otras funcionalidades requeridas por el proyecto.

Contenido:
- `main.c`: programa que configura los pines seleccionados como salidas y pone los valores en HIGH para encender los LEDs.

Notas:
- Asegúrate de usar resistencias limitadoras para los LEDs al conectarlos al protoboard.

```