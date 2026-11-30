# 🧬 Maximización de Unos mediante Evolución

🟢 **Dificultad:** Básica · 🧠 **Técnica:** Algoritmo genético · 📐 **Representación:** Vectores binarios

## 📝 Enunciado

Implementa un algoritmo genético que busque una cadena binaria con la mayor cantidad posible de unos.

Cada individuo es un cromosoma de `cantidadGenes` bits. Su **fitness** corresponde a la cantidad de unos presentes en él.

En este ejercicio, un cromosoma formado únicamente por ceros se considera una **aberración** y no puede incorporarse a la población.

Integra los componentes de los ejercicios anteriores para evolucionar una población durante `cantidadGeneraciones` generaciones:

1. Genera una población inicial de individuos válidos.
2. Selecciona padres mediante ruleta con fitness acumulados.
3. Genera hijos mediante cruce de un punto y añade los válidos a la población.
4. Genera, por separado, una versión mutada de cada padre y añade las versiones válidas a la población.
5. Conserva los mejores individuos para formar la siguiente generación.

**El cruce y la mutación trabajan sobre los mismos padres originales de forma independiente.** No se mutan los hijos del cruce ni se modifican los padres originales.

El programa debe mostrar el mejor fitness de la población inicial y de cada nueva generación. Al finalizar, muestra el mejor cromosoma encontrado y su fitness.

## 🧪 Ejemplo de ejecución

Para los siguientes parámetros:

```text
Cantidad de individuos: 6
Cantidad de genes: 8
Cantidad de generaciones: 5
Tasa de seleccion: 0.8
Proporcion de corte: 0.5
Tasa de mutacion: 0.1
```

Se seleccionan `5` padres por generación:

```text
round(6 × 0.8) = 5
```

Cada padre recibe un intento de mutación:

```text
round(8 × 0.1) = 1
```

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
- Se permiten cromosomas repetidos.

### 🌱 Población inicial

- Genera cromosomas binarios aleatorios.
- Comprueba cada cromosoma antes de incorporarlo a la población.
- Si es una aberración, descártalo y genera otro.
- Continúa hasta reunir exactamente `cantidadIndividuos` individuos válidos.

### 🎡 Selección de padres (selección por torneo)

- Utiliza selección por ruleta mediante fitness acumulados.
- Calcula la cantidad de padres mediante:

  ```text
  cantidadPadres = round(cantidadIndividuos × TASA_SELECCION)
  ```

- `TASA_SELECCION` pertenece al intervalo `(0, 1]`.
- Elige parámetros que produzcan al menos dos padres.
- La selección es con reemplazo: un individuo puede seleccionarse más de una vez.
- Sortea cada ticket entre `0` y `fitnessTotal - 1`, inclusive.
- Selecciona al primer individuo cuyo acumulado sea estrictamente mayor que el ticket.
- Como la población es no vacía y todos sus individuos tienen fitness positivo, el fitness total siempre es mayor que cero.

### 🔀 Cruce de un punto (casamiento)

- Recorre todas las parejas ordenadas de índices distintos del vector de padres.
- Las parejas `(i, j)` y `(j, i)` generan un hijo cada una.
- Los padres pueden tener cromosomas iguales debido a la selección con reemplazo.
- Siempre se aplica el cruce.
- Calcula el corte mediante:

  ```text
  puntoDeCorte = round(PUNTO_CORTE × cantidadGenes)
  ```

- `PUNTO_CORTE` representa una proporción de la longitud, no una probabilidad.
- Elige una proporción que produzca un corte entre `1` y `cantidadGenes - 1`, inclusive.
- El hijo recibe el segmento inicial del primer padre y el segmento final del segundo.
- Comprueba la validez del hijo inmediatamente después del cruce.
- Añade los hijos válidos a la población.
- Descarta las aberraciones sin generar sustitutos.
- No modifiques los padres originales ni apliques mutación a estos hijos.

Con `k` padres seleccionados se generan `k × (k - 1)` hijos antes de descartar aberraciones.

### 🧬 Mutación de los padres

- Trabaja sobre una copia independiente de cada padre seleccionado.
- Calcula la cantidad de intentos mediante:

  ```text
  cantidadMutaciones = round(cantidadGenes × TASA_MUTACION)
  ```

- `TASA_MUTACION` pertenece al intervalo `[0, 1]`.
- Esta tasa determina la cantidad de intentos por padre; no representa una probabilidad de decidir si ese padre muta.
- En cada intento, elige una posición al azar y niega su bit.
- Las posiciones pueden repetirse. Negar dos veces el mismo bit restaura su valor anterior.
- Por ello, la cantidad de intentos no garantiza la misma cantidad de posiciones distintas modificadas.
- Si el redondeo produce cero intentos, la copia conserva el cromosoma original.
- Comprueba la validez después de completar todos los intentos.
- Añade la versión mutada si es válida; de lo contrario, descártala sin generar un sustituto.
- No modifiques el vector de padres original.

Esta variante es diferente de la practicada en el ejercicio 3, donde se utilizaba una probabilidad por individuo para decidir si cambiar un único bit.

### 🏆 Regenerar población

- Reúne la población actual, los hijos válidos del cruce y las versiones mutadas válidas de los padres.
- Ordena el conjunto de mayor a menor fitness.
- Conserva exactamente `cantidadIndividuos` individuos para la siguiente generación.
- En los empates puedes conservar cualquier orden.
- No elimines clones en este ejercicio.
- Los individuos originales permanecen disponibles para el reemplazo.
- Si todos los candidatos nuevos se descartan, conserva la población actual.

Este reemplazo conserva las mejores soluciones disponibles. Por ello, el mejor fitness **no debe disminuir entre generaciones**.

### 🛠️ Organización y finalización

- Reutiliza las funciones de generación, evaluación, detección de aberraciones y selección.
- Separa la generación de hijos por cruce de la generación de versiones mutadas de los padres.
- Implementa una función para seleccionar supervivientes y otra para coordinar el algoritmo.
- Mantén la impresión de resultados separada de la selección y de los operadores genéticos.
- Inicializa la semilla aleatoria una sola vez al comenzar el programa.
- Ejecuta todas las generaciones indicadas, incluso si antes encuentras un cromosoma formado únicamente por unos.
- La población debe mantener su tamaño y contener únicamente individuos válidos después de cada reemplazo.
- No se requiere aplicar inversión en este ejercicio.

El fitness máximo posible es `cantidadGenes`, pero el algoritmo **no garantiza alcanzarlo en la cantidad de generaciones indicada**.

⬅️ [Volver al nivel básico](..)