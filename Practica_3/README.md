Practica 3 - Practica3

Descripción de la práctica:

La tarea consiste en conectar tres botones a un microcontrolador como entradas y un display de 7 segmentos como salida. Los estudiantes deben programar el microcontrolador para decodificar las combinaciones de entrada de los botones en números específicos que se mostrarán en el display de 7 segmentos. Las combinaciones de los botones (expresadas en código binario con tres bits) deben corresponder a los números 0, 1, 2, 3, 4, 5, 6, 7 mostrados en el display.

Recomendaciones:
- Utilizar pull-ups o pull-downs según la configuración de hardware.
- Implementar una tabla de mapeo (lookup table) o una función `switch` que convierta el código binario de 3 bits al patrón de segmentos del display.
- Considerar antirrebote en las entradas de los botones.