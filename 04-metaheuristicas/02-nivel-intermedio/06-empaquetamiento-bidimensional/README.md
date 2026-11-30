# ⏱️ Programación de Trabajos con Fechas Límite

🟡 **Dificultad:** Intermedia · 🧠 **Técnica:** Construcción voraz aleatorizada con múltiples inicios
· 📐 **Representación:** Vector de trabajos y secuencia de ejecución
## 📝 Enunciado

Un taller dispone de una sola máquina y recibe varios trabajos. Cada trabajo tiene una duración, una fecha límite y una ganancia.

Un trabajo solo genera su ganancia si **termina como máximo en su fecha límite**. El taller puede rechazar trabajos y no está obligado a procesarlos todos.

Implementa un procedimiento que construya distintas programaciones mediante una **lista restringida de candidatos (RCL)**, procurando **maximizar la ganancia total**.

En cada paso, considera únicamente los trabajos pendientes que todavía puedan terminar dentro de su fecha límite si se agregan al final de la secuencia actual.

Debes identificar y justificar el criterio de evaluación utilizado para construir la RCL. Selecciona aleatoriamente un trabajo de esa lista, agrégalo a la programación y actualiza el tiempo de la máquina.

Realiza varias construcciones y conserva la mejor programación encontrada, sin aplicar búsqueda local. Muestra el orden de ejecución, los tiempos de finalización y la ganancia total.

## 🧪 Ejemplo de ejecución

Para los siguientes trabajos, con fechas límite medidas en horas desde el instante `0`:

| Trabajo | A | B | C | D | E | F | G | H |
|---|---|---|---|---|---|---|---|---|
| Duración | 3 | 2 | 4 | 1 | 3 | 2 | 5 | 1 |
| Fecha límite | 8 | 4 | 6 | 5 | 9 | 10 | 12 | 12 |
| Ganancia | 50 | 40 | 65 | 25 | 55 | 45 | 80 | 20 |

Con `α = 1.0` y `1000` iteraciones, una programación factible es:

```text
Alfa: 1
Iteraciones: 1000

Trabajos seleccionados: [H, E, D, F, G]
Finalizacion de cada trabajo: [1, 4, 5, 7, 12] h

Tiempo total de uso de la maquina: 12h
Ganancia total: 225
Trabajos no seleccionados: [A, B, C]
```

Los trabajos se muestran en el orden en que se ejecutan. Cada uno comienza inmediatamente después de terminar el anterior.

Por ejemplo, A comienza en la hora `3` y termina en la hora `6`, cumpliendo su fecha límite de `8`.

Esta programación ilustra una construcción factible; no demuestra optimalidad ni establece el resultado obligatorio de las iteraciones. El resultado puede variar según el criterio, la semilla y el generador aleatorio utilizados.

Los datos en C++ son:

```cpp
struct Trabajo {
    char nombre;
    int duracion;
    int fechaLimite;
    int ganancia;
};

const vector<Trabajo> trabajos{
    {'A', 3, 8, 50},
    {'B', 2, 4, 40},
    {'C', 4, 6, 65},
    {'D', 1, 5, 25},
    {'E', 3, 9, 55},
    {'F', 2, 10, 45},
    {'G', 5, 12, 80},
    {'H', 1, 12, 20}
};
```

## 🚧 Restricciones y suposiciones

- Las duraciones, fechas límite y ganancias son enteros positivos.
- Los trabajos tienen identificadores únicos y se reciben sin ordenar.
- Todos los trabajos están disponibles desde el instante `0`.
- La máquina procesa un solo trabajo a la vez, sin interrupciones.
- Cada trabajo se selecciona como máximo una vez.
- Cada trabajo seleccionado se agrega al final de la secuencia; no se permite reordenar los trabajos ya seleccionados.
- Un trabajo es factible si el tiempo actual de la máquina más su duración es menor o igual a su fecha límite.
- Los trabajos no seleccionados no generan ganancias ni penalizaciones.
- No hay tiempos adicionales de preparación ni de traslado.
- La RCL se actualiza después de cada elección y solo incluye trabajos pendientes factibles.
- Cada construcción comienza con la máquina disponible en el instante `0`, sin trabajos seleccionados y con ganancia cero.
- La construcción termina cuando no quedan trabajos factibles.
- `α` pertenece a `[0, 1]`; las iteraciones son positivas y la semilla se inicializa una sola vez.
- Conserva la programación de mayor ganancia; en empate, mantén la primera.
- No se permite fuerza bruta, backtracking, programación dinámica ni búsqueda local.

⬅️ [Volver al índice](..)