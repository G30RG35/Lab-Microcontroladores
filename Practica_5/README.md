Practica 5 - Practica5

```markdown
Practica 5 - Practica5

📃 **Instrucciones:**
En esta práctica, el objetivo es crear un contador manual ascendente-descendente utilizando un solo display de 7 segmentos (cátodo o ánodo común), que mostrará números del 0 al 9. Se implementarán dos botones: uno para incrementar (+1) y otro para decrementar (-1) el número en el display. Además, se establecerá un límite para que cuando llegue a 0 se quede allí hasta que se incremente y un tope para 9 para que se quede allí hasta que se decremente.

📄 **Funcionamiento:**
El usuario interactuará con los botones para aumentar o disminuir el número mostrado en el display. Se aplicará una técnica de antirrebote tanto a nivel de hardware como en el firmware para evitar lecturas erráticas de los botones sin usar interrupciones internas o externas.

📄 **Requerimientos:**

Emplear el método de antirrebote basado en retardo (delay) en uno solo de los botones, **que el otro botón utilice cualquier otro método evitando delay y** sin usar interrupciones internas o externas.
```
Este directorio contiene únicamente `main.c` de la práctica 5.