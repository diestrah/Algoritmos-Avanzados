# 🎒 Mochila con Algoritmo Genético Binario

🟢 **Dificultad:** Básica · 🧠 **Técnica:** Algoritmo genético · 📐 **Representación:** Vector binario de selección

## 📝 Enunciado

Dispones de un conjunto de objetos. Cada uno tiene un **peso** y un **beneficio**. Debes seleccionar cuáles colocar en una mochila para maximizar el beneficio total sin superar su capacidad.

Representa cada solución mediante un cromosoma binario:

- `1`: el objeto correspondiente se incluye.
- `0`: el objeto correspondiente no se incluye.

El **fitness** de un individuo válido es la suma de los beneficios de los objetos seleccionados.

En este ejercicio, se considera una **aberración** cualquier cromosoma que supere la capacidad de la mochila o que no seleccione ningún objeto.

Implementa un algoritmo genético que:

1. Genere una población inicial de individuos válidos y distintos.
2. Seleccione padres mediante ruleta con fitness acumulados.
3. Genere hijos mediante cruce de un punto y añada los válidos a la población.
4. Genere, por separado, una versión mutada de cada padre y añada las versiones válidas.
5. Elimine clones del conjunto formado por la población actual y los nuevos candidatos.
6. Conserve los mejores individuos para la siguiente generación.

**El cruce y la mutación trabajan sobre los mismos padres originales de forma independiente.** No se mutan los hijos del cruce ni se modifican los padres originales.

## 🧪 Ejemplo de ejecución

Para una mochila con capacidad `15` y los siguientes objetos:

| Objeto | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|
| Peso | 2 | 3 | 4 | 5 | 8 | 9 |
| Beneficio | 6 | 8 | 9 | 12 | 20 | 22 |

Con los parámetros:

```text
Cantidad de individuos: 6
Cantidad de generaciones: 20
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
round(6 × 0.1) = 1
```

Un posible fragmento de la salida final es:

```text
Mejor cromosoma encontrado: 1 0 0 1 1 0
Objetos seleccionados: 1 4 5
Peso total: 15
Beneficio total: 38
Capacidad restante: 0
```

Los resultados pueden variar según la semilla, la población inicial y las elecciones aleatorias. No se exige obtener exactamente esta selección.

## 🚧 Restricciones y suposiciones

- Hay al menos dos objetos.
- Los pesos, beneficios y la capacidad son enteros positivos.
- Cada posición del cromosoma corresponde siempre al mismo objeto.
- Cada objeto puede seleccionarse como máximo una vez.
- Cada cromosoma tiene un gen por objeto y contiene únicamente valores `0` o `1`.
- La población contiene al menos dos individuos.
- Existen suficientes cromosomas válidos distintos para completar la población solicitada.
- La población inicial y cada población resultante del reemplazo deben contener únicamente individuos válidos y distintos.

### 🌱 Población inicial

- Genera cromosomas binarios aleatorios.
- Descarta los cromosomas que excedan la capacidad o no seleccionen objetos.
- Descarta también los cromosomas que ya estén presentes en la población.
- Continúa hasta reunir exactamente `cantidadIndividuos` individuos válidos y distintos.

### 🎡 Fitness y selección

- Comprueba la factibilidad mediante el peso total.
- Evalúa la calidad mediante el beneficio total.
- **Peso y beneficio cumplen funciones distintas:** el fitness corresponde al beneficio.
- Selecciona padres mediante ruleta con fitness acumulados.
- Calcula la cantidad de padres mediante:

  ```text
  cantidadPadres = round(cantidadIndividuos × TASA_SELECCION)
  ```

- `TASA_SELECCION` pertenece al intervalo `(0, 1]`.
- Elige parámetros que produzcan al menos dos padres.
- Sortea cada ticket entre `0` y `fitnessTotal - 1`, inclusive.
- Selecciona al primer individuo cuyo acumulado sea estrictamente mayor que el ticket.
- La selección es con reemplazo: un mismo individuo puede aparecer varias veces en el vector de padres.
- Como los beneficios son positivos y ningún individuo admitido está vacío, el fitness total siempre es positivo.

### 🔀 Cruce de un punto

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
- Descarta las aberraciones sin repararlas ni generar sustitutos.
- No modifiques los padres originales ni apliques mutación a estos hijos.

Con `k` padres seleccionados se generan `k × (k - 1)` hijos antes de descartar aberraciones y eliminar clones.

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
- Añade la versión mutada si es válida.
- Descarta las versiones inválidas sin repararlas ni generar sustitutos.
- No modifiques el vector de padres original.

### 👥 Eliminación de clones

- Dos individuos son clones si sus cromosomas coinciden en todas las posiciones.
- Reúne la población actual, los hijos válidos y las versiones mutadas válidas de los padres.
- Elimina clones antes de ordenar y recortar.
- Conserva una sola copia de cada cromosoma.
- Puedes utilizar un `map<vector<int>, bool>` para identificar los cromosomas distintos.
- El orden del mapa no representa la calidad de los individuos; después debes ordenarlos por fitness.
- No elimines repeticiones del vector de padres: la selección sigue siendo con reemplazo.

### 🏆 Reemplazo y finalización

- Ordena los individuos únicos de mayor a menor beneficio.
- En caso de empate de beneficio, prioriza al individuo de menor peso.
- Si también empatan en peso, puedes conservar cualquier orden.
- Conserva exactamente `cantidadIndividuos` individuos.
- Los individuos originales permanecen disponibles para el reemplazo, por lo que siempre existen suficientes cromosomas distintos para mantener el tamaño de población.
- Si no se obtiene ningún candidato válido nuevo, conserva la población actual.
- Ejecuta todas las generaciones indicadas.
- Muestra el mejor beneficio de la población inicial y de cada nueva generación.
- Al finalizar, muestra el cromosoma, los objetos seleccionados, el peso, el beneficio y la capacidad restante.

El mejor beneficio no debe disminuir entre generaciones.

## 🛠️ Organización

- Separa el cálculo del peso, el cálculo del fitness y la detección de aberraciones.
- Implementa funciones para generar la población, seleccionar padres, generar hijos, generar versiones mutadas, eliminar clones y seleccionar supervivientes.
- Reutiliza los componentes del ejercicio 4 y adapta la evaluación y la validación al problema de la mochila.
- Mantén la impresión de resultados separada de la selección y de los operadores genéticos.
- Inicializa la semilla aleatoria una sola vez al comenzar el programa.
- No se requiere aplicar inversión en este ejercicio.
- No se permite resolver mediante fuerza bruta, backtracking ni programación dinámica.

El algoritmo busca buenas selecciones, pero **no garantiza encontrar el beneficio óptimo**.

⬅️ [Volver al nivel básico](..)