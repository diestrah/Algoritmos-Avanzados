# 🧬 Maximización de Unos mediante Evolución

🟢 **Dificultad:** Básica · 🧠 **Técnica:** Algoritmo genético · 📐 **Representación:** Vectores binarios

## 📝 Enunciado

Implementa un algoritmo genético que busque una cadena binaria con la mayor cantidad posible de unos.

Cada individuo es un cromosoma de `cantidadGenes` bits. Su **fitness** corresponde a la cantidad de unos presentes en él.

En este ejercicio, un cromosoma formado únicamente por ceros se considera una **aberración** y no puede incorporarse a la población.

Integra los componentes de los ejercicios anteriores para evolucionar una población durante `cantidadGeneraciones` generaciones:

1. Genera una población inicial de individuos válidos.
2. Selecciona padres mediante ruleta con fitness acumulados.
3. Genera hijos mediante cruce de un punto.
4. Aplica una decisión de mutación por hijo; si ocurre, niega un único bit elegido al azar.
5. Descarta los hijos que sean aberraciones después de la mutación.
6. Forma la siguiente generación conservando los mejores individuos entre la población actual y los hijos válidos.

El programa debe mostrar el mejor fitness de la población inicial y de cada nueva generación. Al finalizar, muestra el mejor cromosoma encontrado y su fitness.

## 🧪 Ejemplo de ejecución

Para los siguientes parámetros:

```text
Cantidad de individuos: 6
Cantidad de genes: 8
Cantidad de generaciones: 5
Tasa de seleccion: 0.8
Proporcion de corte: 0.5
Probabilidad de mutacion: 0.1
```

Se seleccionan `5` padres por generación, pues `round(6 × 0.8) = 5`.

Una posible salida es:

```text
Generacion 0 | Mejor fitness: 6
Generacion 1 | Mejor fitness: 7
Generacion 2 | Mejor fitness: 7
Generacion 3 | Mejor fitness: 8
Generacion 4 | Mejor fitness: 8
Generacion 5 | Mejor fitness: 8

Mejor cromosoma encontrado: 1 1 1 1 1 1 1 1
Mejor fitness encontrado: 8
```

La generación `0` corresponde a la población inicial.

Los resultados pueden variar según la semilla, la población inicial y las elecciones aleatorias. No se exige reproducir esta salida.

## 🚧 Restricciones y suposiciones

- `cantidadIndividuos` es mayor o igual que dos.
- `cantidadGenes` es mayor o igual que dos.
- `cantidadGeneraciones` es un entero positivo.
- Representa cada individuo mediante un `vector<int>` y la población mediante un `vector<vector<int>>`.
- Cada gen contiene únicamente `0` o `1`.
- Cada individuo válido debe contener al menos un uno.
- El fitness de un individuo válido pertenece al intervalo `[1, cantidadGenes]`.
- Se permiten individuos repetidos.

### 🌱 Población inicial

- Genera cromosomas binarios aleatorios.
- Comprueba cada cromosoma antes de incorporarlo a la población.
- Si es una aberración, descártalo y genera otro.
- Continúa hasta reunir exactamente `cantidadIndividuos` individuos válidos.

### 🎡 Selección de padres

- Utiliza selección por ruleta mediante fitness acumulados.
- Calcula la cantidad de padres mediante `round(cantidadIndividuos × tasaSeleccion)`.
- `tasaSeleccion` pertenece al intervalo `(0, 1]`.
- Elige parámetros que produzcan al menos dos padres.
- La selección es con reemplazo: un individuo puede seleccionarse más de una vez.
- Sortea cada ticket entre `0` y `fitnessTotal - 1`, inclusive.
- Selecciona al primer individuo cuyo acumulado sea estrictamente mayor que el ticket.
- Como todos los individuos admitidos tienen fitness positivo, el fitness total siempre es mayor que cero.

### 🔀 Cruce de un punto

- Recorre todas las parejas ordenadas de índices distintos del vector de padres.
- Las parejas `(i, j)` y `(j, i)` generan hijos mediante llamadas independientes.
- Los padres pueden tener cromosomas iguales debido a la selección con reemplazo.
- Cada pareja genera un único hijo.
- Siempre se aplica el cruce.
- Calcula el corte mediante:

  ```text
  puntoDeCorte = (int)round(PUNTO_CORTE × cantidadGenes)
  ```

- La conversión a entero redondea la parte decimal.
- Elige una proporción que produzca un corte entre `1` y `cantidadGenes - 1`, inclusive.
- El hijo recibe el segmento inicial del primer padre y el segmento final del segundo.
- Los padres originales no se modifican.

Con `k` padres seleccionados se generan `k × (k - 1)` hijos antes de descartar aberraciones.

### 🧬 Mutación y validación

- Realiza una única decisión de mutación por hijo.
- Si ocurre la mutación, elige aleatoriamente una posición y niega ese bit.
- Cada hijo cambia como máximo un bit durante la mutación.
- La probabilidad de mutación pertenece al intervalo `[0, 1]`.
- Con probabilidad `0`, ningún bit cambia.
- Con probabilidad `1`, cambia exactamente un bit de cada hijo.
- Si utilizas sorteos con `rand() % 100`, trabaja con probabilidades en pasos de `0.01`.
- Comprueba la validez del hijo después de aplicar la mutación.
- Si queda formado únicamente por ceros, descártalo.
- No generes otro hijo para sustituir uno descartado.
- Un hijo formado únicamente por ceros antes de mutar puede aceptarse si la mutación lo convierte en un individuo válido.

### 🏆 Reemplazo

- Reúne los individuos de la población actual y los hijos válidos.
- Ordena el conjunto de mayor a menor fitness.
- Conserva exactamente `cantidadIndividuos` individuos para la siguiente generación.
- En los empates puedes conservar cualquier orden.
- No elimines clones en este ejercicio.
- Si todos los hijos se descartan, conserva la población actual.

Este reemplazo conserva las mejores soluciones disponibles. Por ello, el mejor fitness **no debe disminuir entre generaciones**.

### 🛠️ Organización y finalización

- Reutiliza las funciones de generación, evaluación, detección de aberraciones, selección, cruce y mutación.
- Implementa una función para seleccionar supervivientes y otra para coordinar el algoritmo.
- Mantén la impresión de resultados separada de las funciones de selección y de los operadores genéticos.
- Inicializa la semilla aleatoria una sola vez al comenzar el programa.
- Ejecuta todas las generaciones indicadas, incluso si antes encuentras un cromosoma formado únicamente por unos.
- La población debe mantener su tamaño y contener únicamente individuos válidos después de cada reemplazo.
- En este ejercicio no se requiere aplicar inversión.

El fitness máximo posible es `cantidadGenes`, pero el algoritmo **no garantiza alcanzarlo en la cantidad de generaciones indicada**.

⬅️ [Volver al nivel básico](..)