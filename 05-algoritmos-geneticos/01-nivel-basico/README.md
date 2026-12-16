# 🟢 Nivel básico

Este nivel introduce los componentes de un **algoritmo genético**, desde la generación y evaluación de individuos hasta la resolución del problema de la mochila.

Los ejercicios avanzan desde prácticas aisladas hasta la integración de población, selección, operadores genéticos y reemplazo.

## 🎯 Objetivos

Al finalizar este nivel deberías poder:

- Representar individuos mediante cromosomas binarios.
- Generar y evaluar una población inicial.
- Seleccionar padres mediante ruleta con fitness acumulados.
- Aplicar cruce de un punto y cruce uniforme.
- Implementar mutación e inversión de cromosomas binarios.
- Detectar aberraciones según las restricciones del ejercicio.
- Eliminar clones cuando corresponda.
- Conservar las mejores soluciones durante el reemplazo.
- Adaptar el algoritmo al problema de la mochila.

## 📚 Ejercicios


| # | Ejercicio | Habilidad nueva | Relacionado con |
|---|-----------|-----------------|-----------------|
| 1 | [🧬 Población de cadenas binarias](01-poblacion-de-cadenas-binarias) | Generar, validar y evaluar una población | Base de todas las preguntas de algoritmos genéticos (Lab 5 y Examen 2) |
| 2 | [🎯 Selección de individuos por ruleta](02-seleccion-de-individuos-por-ruleta) | Seleccionar padres con ruleta por acumulados | Base de todas las preguntas de algoritmos genéticos (Lab 5 y Examen 2) |
| 3 | [🔀 Cruce, mutación e inversión de cadenas binarias](03-cruce-y-mutacion-de-cadenas-binarias) | Aplicar los operadores genéticos por separado | Lab 2: 2018-2 (P2) |
| 4 | [🧬 Maximización de unos mediante evolución](04-maximizacion-de-unos-mediante-evolucion) | Integrar el ciclo evolutivo por generaciones | Base de todas las preguntas de algoritmos genéticos (Lab 5 y Examen 2) |
| 5 | [🎒 Mochila con algoritmo genético binario](05-mochila-con-algoritmo-genetico-binario) | Descartar aberraciones y eliminar clones | Lab 5: 2026-2 (P1); Examen 2: 2024-1 (P2) |

> Los ciclos anteriores a 2024 corresponden al curso INF263 Algoritmia (en C, con otro temario).

## 🎡 Selección por ruleta

La selección utiliza fitness acumulados, sin necesidad de calcular porcentajes explícitos:

1. Acumula los fitness respetando el orden de la población.
2. Sortea un ticket entre `0` y `fitnessTotal - 1`.
3. Selecciona al primer individuo cuyo acumulado sea estrictamente mayor que el ticket.

La selección es **con reemplazo**: un mismo individuo puede elegirse varias veces como padre, aunque la población no contenga clones.

En los ejercicios de selección de este nivel, los individuos admitidos tienen fitness positivo, por lo que el fitness total siempre es mayor que cero.

## 🔀 Operadores genéticos

### Cruce

En el cruce de un punto, calcula el corte mediante:

```text
puntoDeCorte = round(PUNTO_CORTE × cantidadGenes)
```

`PUNTO_CORTE` representa una proporción de la longitud. Elige parámetros que produzcan un corte entre `1` y `cantidadGenes - 1`.

En el cruce uniforme, cada gen se hereda del padre o de la madre con probabilidad `0.5`. Esto no obliga a heredar exactamente la mitad de cada uno.

### Mutación

Este nivel presenta dos variantes:

| Ejercicio | Regla de mutación |
|---|---|
| 3 | Con una probabilidad por individuo, niega un único bit elegido al azar. |
| 4 y 5 | Sobre una copia de cada padre, realiza `round(cantidadGenes × TASA_MUTACION)` intentos de negación de bits elegidos al azar. |

En los ejercicios 4 y 5, las posiciones pueden repetirse. Negar dos veces el mismo bit restaura su valor anterior; por ello, la cantidad de intentos no equivale necesariamente a la cantidad de posiciones distintas modificadas.

**Una probabilidad de mutación y una tasa que determina intentos tienen significados diferentes.**

### Inversión

Siguiendo la definición utilizada en el curso, la inversión binaria **niega todos los bits del cromosoma**, sin cambiar su orden.

```text
Original:  1 1 0 0 1 0
Invertido: 0 0 1 1 0 1
```

Se practica de forma aislada en el ejercicio 3. No se exige incorporarla a los ejercicios 4 y 5.

## 🔁 Integración de los ejercicios 4 y 5

El cruce y la mutación generan candidatos independientes a partir de los mismos padres seleccionados:

- **Cruce:** genera un hijo por cada pareja ordenada de índices distintos del vector de padres.
- **Mutación:** genera una versión mutada de una copia de cada padre.
- **Validación:** comprueba cada candidato después de completar el operador correspondiente.
- **Reemplazo:** reúne la población actual y los candidatos válidos, y conserva los mejores.

No se mutan los hijos del cruce ni se modifican los padres originales.

Con `k` padres seleccionados, se generan hasta `k × (k - 1)` hijos y `k` versiones mutadas antes de descartar aberraciones.

## 🚧 Aberraciones y clones

La invalidez depende de las restricciones de cada ejercicio.

- En los ejercicios 1, 2 y 4, se excluyen los cromosomas formados únicamente por ceros.
- El ejercicio 3 estudia operadores sin exigir validación de aberraciones.
- En mochila, se excluyen las soluciones vacías y las que superan la capacidad.

Estas condiciones son propias de los ejercicios: **tener fitness cero no constituye una regla universal de invalidez**.

Los clones son cromosomas idénticos:

- Se permiten en los ejercicios 1, 2 y 4.
- En el ejercicio 5, se eliminan durante la generación inicial y antes del reemplazo.
- No se eliminan repeticiones del vector de padres, porque la selección es con reemplazo.

## 🏆 Reemplazo

En los ejercicios 4 y 5, los individuos originales permanecen disponibles junto con los candidatos nuevos.

Después de evaluar y ordenar:

- Conserva exactamente el tamaño de población solicitado.
- En el ejercicio 4, permite cromosomas repetidos.
- En el ejercicio 5, elimina clones y prioriza el menor peso cuando exista empate de beneficio.

Como se conservan las mejores soluciones disponibles, el mejor fitness no debe disminuir entre generaciones.

## ✅ Antes de avanzar

Comprueba que puedes:

- Explicar qué representa cada gen.
- Distinguir la función objetivo de las restricciones.
- Construir los acumulados y localizar el individuo correspondiente a un ticket.
- Diferenciar la tasa de selección, la proporción de corte y los parámetros de mutación.
- Generar candidatos sin modificar los padres originales.
- Mantener el tamaño de población después del reemplazo.
- Justificar cuándo un individuo es inválido y cuándo es un clon.

Inicializa la semilla aleatoria una sola vez al comenzar el programa.

Los resultados pueden variar entre ejecuciones. Encontrar la mejor solución de una población **no demuestra que sea el óptimo del problema**.

## ➡️ Siguiente nivel

[Nivel intermedio](../02-nivel-intermedio)

⬅️ [Volver a algoritmos genéticos](..)