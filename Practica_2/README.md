Practica 2 - Practica2

Descripción de la práctica - "Auto fantástico":

1. Realiza la secuencia del "auto fantástico" con 5 LEDs de salida colocados en una sola fila. La secuencia consiste en un solo LED encendido que se desplaza de derecha a izquierda y regresa (va y vuelve), repitiéndose de forma continua.

2. El tiempo de retardo entre pasos lo elige el usuario (configurable mediante la constante `RETARDO` en `main.c`).

3. Se recomienda implementar la secuencia usando desplazamiento de bits (bit shifting) y ciclos iterativos para la mayor simplicidad y eficiencia.

GIF de referencia:

![Auto fantástico](https://i.gifer.com/origin/ce/ce9090e107d5a2558e341a3fae83f9e1.gif)

Contenido:
- `main.c`: implementación de la secuencia con 5 LEDs utilizando bit shifting y retardo configurable.

Notas:
- Asegúrate de usar resistencias limitadoras para los LEDs al conectarlos al protoboard.
- Si quieres, indico en el README los pines exactos usados por el `main.c` (p. ej. PB0..PB4) — dime cuáles prefieres.