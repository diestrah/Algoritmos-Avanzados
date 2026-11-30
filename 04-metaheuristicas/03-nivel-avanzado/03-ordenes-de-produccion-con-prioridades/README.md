# 🏭 Órdenes de Producción con Prioridades

🔴 **Dificultad:** Avanzada · 🧠 **Técnica:** Construcción voraz aleatorizada con múltiples inicios
· 📐 **Representación:** Vector de órdenes y tiempos de disponibilidad por máquina y línea

## 📝 Enunciado

Una embotelladora dispone de varias líneas de producción idénticas. Cada línea cuenta con cuatro máquinas que procesan las órdenes en esta secuencia:

1. **Llenadora:** 2 minutos por botella.
2. **Gasificadora:** 1 minuto por botella.
3. **Tapadora:** 1.5 minutos por botella.
4. **Etiquetadora:** 1.5 minutos por botella.

Cada orden tiene un identificador, una cantidad de botellas y una prioridad. Un número de prioridad menor indica una mayor urgencia.

Implementa un procedimiento que construya distintas programaciones mediante una **lista restringida de candidatos (RCL)**, procurando **minimizar el tiempo necesario para completar todas las órdenes (makespan)**. Este valor es el mayor tiempo de finalización entre las líneas.

Desarrolla dos variantes:

- **Sin prioridades:** construye la RCL favoreciendo las órdenes con mayor cantidad de botellas.
- **Con prioridades:** considera únicamente las órdenes pendientes de mayor urgencia y, dentro de ese grupo, construye la RCL favoreciendo las de mayor cantidad de botellas.

En ambas variantes, selecciona aleatoriamente una orden de la RCL y asígnala a una línea. Debes identificar y justificar el criterio utilizado para elegir esa línea, considerando los tiempos de sus cuatro máquinas.

Realiza varias construcciones y conserva la mejor programación de cada variante, sin aplicar búsqueda local.

## 🧪 Ejemplo de ejecución

Para `2` líneas de producción y las siguientes órdenes:

| Orden | A | B | C | D | E | F | G | H |
|---|---|---|---|---|---|---|---|---|
| Cantidad de botellas | 20 | 18 | 12 | 16 | 14 | 8 | 10 | 6 |
| Prioridad | 1 | 1 | 1 | 2 | 2 | 2 | 3 | 3 |

Con `α = 0.3` y `1000` iteraciones, una programación factible para la variante con prioridades es:

```text
Variante: con prioridades
Lineas de produccion: 2
Alfa: 0.3
Iteraciones: 1000

Orden de seleccion: [A, B, C, D, E, F, G, H]

Linea 1:
Ordenes: [A, D, F, H]
Finalizacion de cada orden: [120, 144, 156, 165] min
Tiempo de finalizacion: 165 min

Linea 2:
Ordenes: [B, C, E, G]
Finalizacion de cada orden: [108, 126, 147, 162] min
Tiempo de finalizacion: 162 min

Tiempo para completar todas las ordenes: 165 min
```

En este ejemplo, cada orden se asigna a la línea cuya etiquetadora tiene el menor tiempo de finalización acumulado. En empate, se elige la línea de menor número.

Los tiempos se miden desde el instante `0` y corresponden a la salida de cada orden de la etiquetadora. Una nueva orden puede comenzar en la llenadora mientras la anterior continúa en otra máquina.

El ejemplo no demuestra optimalidad ni establece el resultado obligatorio de las iteraciones. La programación obtenida puede variar según el criterio de asignación, la semilla y el generador aleatorio utilizados. Presenta también los resultados de la variante sin prioridades.

Los datos en C++ son:

```cpp
const vector<Orden> ordenes{
    {'A', 20, 1},
    {'B', 18, 1},
    {'C', 12, 1},
    {'D', 16, 2},
    {'E', 14, 2},
    {'F', 8, 2},
    {'G', 10, 3},
    {'H', 6, 3}
};
```

## 🚧 Restricciones y suposiciones

- Hay al menos una línea; todas sus máquinas están disponibles desde el instante `0`.
- Las órdenes tienen identificadores únicos, cantidades enteras positivas de botellas y prioridades enteras positivas. Se reciben sin ordenar.
- Cada orden se asigna exactamente una vez a una sola línea y pasa por sus cuatro máquinas, sin cambiar de línea.
- Cada orden se procesa como un lote completo: debe terminar una etapa antes de pasar a la siguiente. El tiempo de procesamiento en cada máquina es la cantidad de botellas multiplicada por su tiempo por botella.
- Cada máquina procesa una sola orden a la vez, sin interrupciones. Máquinas distintas y líneas distintas pueden trabajar simultáneamente.
- Todas las máquinas de una línea respetan la secuencia de órdenes asignadas. Cada nueva orden se agrega al final.
- Una etapa comienza cuando el lote terminó la etapa anterior y la máquina correspondiente está libre. Se permite esperar entre etapas, sin bloquear la máquina anterior; no hay tiempos adicionales de traslado o preparación.
- En la variante con prioridades, todas las órdenes de una prioridad deben haberse asignado antes de seleccionar órdenes de menor urgencia. No es necesario que hayan terminado de producirse.
- La RCL se actualiza después de cada elección y solo incluye órdenes pendientes que correspondan a la variante utilizada. `α` relaja el criterio de cantidad, no la prioridad.
- Justifica el criterio de asignación a líneas y la resolución de empates. Utiliza el mismo criterio en ambas variantes.
- Cada construcción comienza sin órdenes asignadas y con todos los tiempos de disponibilidad en cero.
- `α` pertenece a `[0, 1]`; las iteraciones son positivas y la semilla se inicializa una sola vez.
- Conserva por separado la programación de menor makespan de cada variante; en empate, mantén la primera.
- Los tiempos pueden contener medios minutos: utiliza una representación que los conserve exactamente.
- No se permite fuerza bruta, backtracking, programación dinámica ni búsqueda local.

⬅️ [Volver al índice](..)