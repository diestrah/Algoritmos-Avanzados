# 🎯 Selección de Individuos por Ruleta

🟢 **Dificultad:** Básica · 🧠 **Técnica:** Selección de padres · 📐 **Representación:** Vectores binarios

## 📝 Enunciado

En un algoritmo genético, la selección permite elegir los individuos que participarán como padres en la generación de nuevas soluciones.

Retoma la población de cadenas binarias del ejercicio anterior. El **fitness** de cada individuo seguirá siendo la cantidad de unos presentes en su cromosoma.

Implementa la **selección por ruleta mediante fitness acumulados**. Cada individuo debe ocupar una cantidad de tickets igual a su fitness: los individuos con mayor fitness tendrán más posibilidades de ser seleccionados.

La cantidad de padres se determina mediante el tamaño de la población y una `tasaSeleccion`.

El programa debe mostrar:

- La población inicial y el fitness de cada individuo.
- Los fitness acumulados.
- El ticket sorteado en cada selección.
- Los padres seleccionados y sus evaluaciones.

## 🧪 Ejemplo de ejecución

Para `cantidadIndividuos = 5`, `cantidadGenes = 6` y `tasaSeleccion = 0.6`, se seleccionan `3` padres.

Dada la siguiente población:

```text
Poblacion inicial:

Individuo 1: 1 0 1 0 0 1 | Fitness: 3
Individuo 2: 0 1 0 0 1 0 | Fitness: 2
Individuo 3: 1 1 0 1 1 0 | Fitness: 4
Individuo 4: 0 0 0 0 0 0 | Fitness: 0
Individuo 5: 1 0 1 1 0 1 | Fitness: 4
```

Los acumulados y los tickets correspondientes son:

| Individuo | Fitness | Acumulado | Tickets |
|---|---:|---:|---|
| 1 | 3 | 3 | 0 a 2 |
| 2 | 2 | 5 | 3 a 4 |
| 3 | 4 | 9 | 5 a 8 |
| 4 | 0 | 9 | Ninguno |
| 5 | 4 | 13 | 9 a 12 |

Una posible salida es:

```text
Fitness acumulados: 3 5 9 9 13
Fitness total: 13
Cantidad de padres: 3

Ticket: 10 -> Individuo 5
Ticket: 2  -> Individuo 1
Ticket: 9  -> Individuo 5

Padres seleccionados:

Padre 1: 1 0 1 1 0 1 | Fitness: 4
Padre 2: 1 0 1 0 0 1 | Fitness: 3
Padre 3: 1 0 1 1 0 1 | Fitness: 4
```

Los tickets y los padres seleccionados pueden variar según la semilla y el generador aleatorio utilizados.

Un mismo individuo puede seleccionarse más de una vez.

## 🚧 Restricciones y suposiciones

- La población es no vacía.
- Todos los cromosomas tienen la misma cantidad positiva de genes.
- Cada gen contiene únicamente `0` o `1`.
- El fitness es la cantidad de unos del cromosoma.
- Se permiten cromosomas repetidos.
- Descarta los cromosomas conformados por únicamente ceros.
- `tasaSeleccion` pertenece al intervalo `(0, 1]`.
- Calcula la cantidad de padres mediante `round(cantidadIndividuos * tasaSeleccion)`.
- Si la cantidad calculada es cero, devuelve una lista de padres vacía.
- La selección no debe modificar la población original.
- La selección es **con reemplazo**: elegir un individuo no lo elimina de la población.

### 🎡 Ruleta mediante acumulados

Cuando el fitness total sea positivo:

- Construye los acumulados respetando el orden de la población.
- Sortea un ticket entero entre `0` y `fitnessTotal - 1`, inclusive.
- Selecciona al primer individuo cuyo acumulado sea **estrictamente mayor** que el ticket.
- Realiza un nuevo sorteo por cada padre solicitado.
- Un individuo con fitness cero no recibe tickets.

No es necesario dividir cada fitness entre el total ni convertirlo a un porcentaje.

### 🛠️ Organización

- Reutiliza las funciones de generación, evaluación e impresión del ejercicio anterior.
- Separa la construcción de los acumulados de la selección de padres.
- En este ejercicio no se aplican cruce, mutación, inversión ni reemplazo generacional.

## 💭 Para analizar

- ¿Por qué el individuo con fitness cero no recibe tickets?
- ¿Por qué debe buscarse un acumulado estrictamente mayor que el ticket?
- ¿Qué ocurre si todos los individuos tienen el mismo fitness positivo?

La selección favorece a los individuos con mayor fitness, pero **no garantiza que todos los padres sean los mejores de la población**.

⬅️ [Volver al nivel básico](..)