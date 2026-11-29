# 🧬 Algoritmos Genéticos

Los algoritmos genéticos buscan soluciones a problemas de optimización mediante una población de individuos. A partir de ella, seleccionan padres y aplican operadores genéticos para generar nuevas soluciones.

Este tema propone ejercicios progresivos orientados a la teoría del curso y a las variantes de sus evaluaciones. El objetivo es aprender a interpretar un problema, diseñar su representación e implementar una solución en C++.

Estos algoritmos buscan soluciones de buena calidad, pero **no garantizan encontrar el óptimo**.

## 🎯 Objetivos

Al completar los ejercicios deberías poder:

- Interpretar el objetivo y las restricciones de un problema.
- Representar soluciones mediante cromosomas binarios, enteros o permutaciones.
- Definir una función de evaluación.
- Generar y validar una población inicial.
- Seleccionar padres mediante el método de la ruleta.
- Implementar casamiento, mutación e inversión.
- Detectar individuos inválidos y eliminar clones.
- Controlar el tamaño de la población y conservar buenas soluciones.
- Utilizar la construcción GRASP para inicializar una población.
- Comparar resultados de varias ejecuciones y justificar decisiones.

## 📚 Niveles

| Nivel | Enfoque | Orientación |
|---|---|---|
| [🟢 Básico](01-nivel-basico) | Practicar los componentes de un algoritmo genético por separado y luego integrarlos. | Indicaciones explícitas y ejemplos pequeños. |
| [🟡 Intermedio](02-nivel-intermedio) | Adaptar los componentes a problemas de selección, asignación y recorridos. | Algunas decisiones quedan a cargo del estudiante. |
| [🔴 Avanzado](03-nivel-avanzado) | Combinar restricciones, criterios de evaluación y técnicas. | Enunciados con mayor autonomía, similares a una evaluación. |

La dificultad depende tanto del problema como de las decisiones que debes resolver por tu cuenta.

## 🔁 Esquema de un algoritmo genético

Un algoritmo genético se puede organizar de la siguiente manera:

1. Generar la población inicial.
2. Validar y evaluar los individuos.
3. Seleccionar padres mediante ruleta.
4. Aplicar el casamiento.
5. Aplicar los operadores de mutación e inversión que indique el ejercicio.
6. Comprobar la validez de los nuevos individuos.
7. Formar la siguiente población.
8. Repetir hasta cumplir la condición de parada.

Cada ejercicio establece qué componentes utiliza y cómo se aplican.

## 🧬 Representación cromosómica

| Representación | Posible aplicación |
|---|---|
| Vector binario | Indicar qué objetos o proyectos se seleccionan. |
| Bloques binarios | Codificar el recurso asignado a cada elemento. |
| Vector entero | Asignar tareas, trabajadores o piezas a recursos. |
| Permutación | Representar un orden de visitas o tareas. |
| Permutación con separadores o cortes | Distribuir visitas entre varios vehículos. |

El cruce, la mutación y la inversión deben adaptarse a la representación. Un operador puede conservar algunas propiedades y romper otras, por lo que los individuos resultantes no serán necesariamente válidos.

Si el enunciado exige genes binarios, una representación entera no cumple ese requisito aunque modele el mismo problema.

## 🎯 Fitness y evaluación

La evaluación expresa la calidad de una solución según el objetivo del problema:

- **Maximización:** una ganancia o beneficio mayor es mejor.
- **Minimización:** una distancia, penalización o cantidad de recursos menor es mejor.
- **Prioridades:** se compara primero el objetivo principal y, en caso de empate, el siguiente.

No existe una fórmula universal de fitness ni es obligatorio elevarlo al cuadrado.
### Selección por ruleta mediante acumulados

En este repositorio implementamos la ruleta mediante valores acumulados, sin calcular porcentajes explícitos.

Cada individuo ocupa una cantidad de tickets proporcional a su peso de selección. Cuanto mayor sea ese peso, más posibilidades tendrá de ser elegido.

El procedimiento es:

1. Calcular el peso de selección de cada individuo.
2. Construir un vector con las sumas acumuladas.
3. Sortear un ticket entero entre `0` y `sumaDePesos - 1`.
4. Seleccionar al primer individuo cuyo acumulado sea estrictamente mayor que el ticket.
5. Repetir el sorteo hasta completar la cantidad de padres solicitada.

Por ejemplo:

| Individuo | Peso | Acumulado | Tickets asignados |
|---|---:|---:|---|
| A | 10 | 10 | 0 a 9 |
| B | 30 | 40 | 10 a 39 |
| C | 60 | 100 | 40 a 99 |

Si el ticket es `25`, se selecciona B. Si es `40`, se selecciona C.

Aunque no calculemos porcentajes, A ocupa el 10 % de los tickets, B el 30 % y C el 60 %. Por eso, sortear uniformemente sobre el total equivale a seleccionar proporcionalmente a los pesos.

#### Fitness y peso de selección

El valor objetivo mide la calidad de una solución. El peso de selección determina cuánto espacio ocupa en la ruleta.

En maximización, podemos acumular directamente los fitness cuando son enteros no negativos y su suma es positiva.

En minimización, acumular directamente distancias o penalizaciones favorecería a las peores soluciones. Primero debes transformarlas en pesos que favorezcan los valores menores.

#### Condiciones de funcionamiento

- Los pesos deben ser enteros no negativos para utilizar tickets enteros.
- La suma debe ser positiva y caber en el tipo de dato utilizado.
- Un individuo con peso cero no recibe tickets.
- Si existen fitness negativos, deben transformarse antes de acumularlos.
- Si todos los pesos son cero, debe definirse una alternativa, como seleccionar uniformemente.
- El sorteo debe cubrir todo el intervalo de tickets.
- Los acumulados deben recalcularse cuando cambie la población o sus pesos.

La selección se realiza con reemplazo: un mismo individuo puede ser elegido varias veces como padre, aunque la población no contenga clones.

## 🔀 Operadores genéticos

### Casamiento o cruce

Combina información de los padres para producir hijos.

Los ejercicios pueden utilizar cruce de un punto, uniforme o por bloques. Debes respetar la representación y las condiciones indicadas.

Un cruce no garantiza que los hijos sean válidos ni mejores que sus padres. Por ejemplo, combinar segmentos de dos permutaciones puede producir elementos repetidos.

### Mutación

Modifica uno o varios genes según una regla y una probabilidad.

Según la representación, puede consistir en:

- Cambiar un bit de `0` a `1` o de `1` a `0`.
- Sustituir una asignación por otro valor permitido.
- Intercambiar dos posiciones.

El enunciado debe precisar si la probabilidad se evalúa por gen o por individuo y cuántas modificaciones se realizan.

Una probabilidad de mutación de `0.1` por gen no obliga a modificar exactamente el 10 % de los genes en cada ejecución.

### Inversión

Para evitar ambigüedades, cada ejercicio debe indicar qué parte del cromosoma se invierte.

En este recorrido, **invertir significa revertir el orden de los genes** del cromosoma completo o de un segmento indicado.

Ejemplo de inversión completa:

```text
Original:  1 0 1 1 0
Invertido: 0 1 1 0 1
```

Ejemplo de inversión de un segmento:

```text
Original:  1 | 2 3 4 | 5
Invertido: 1 | 4 3 2 | 5
```

No confundas la inversión del orden con la negación de bits.

La inversión conserva los valores presentes, pero puede cambiar su significado según las posiciones. En representaciones por bloques debes aclarar si inviertes bits o bloques completos.

**Después de aplicar un operador, comprueba las restricciones del problema.**

## 🚧 Aberraciones y clones

Una **aberración** es una solución que incumple las restricciones definidas en el ejercicio. Una solución de menor calidad no es necesariamente inválida.

Algunos ejemplos de invalidez son:

- Superar una capacidad o presupuesto obligatorio.
- Repetir una ciudad en una permutación.
- Utilizar un código que no representa un recurso existente.
- Dejar sin cubrir una asignación obligatoria.
- Seleccionar elementos incompatibles.

Distingue entre las restricciones obligatorias y las condiciones que generan penalizaciones.

Los **clones** son individuos con la misma representación. Tener el mismo valor objetivo no convierte automáticamente a dos individuos en clones.

Según el problema, puede eliminarse su repetición para conservar diversidad.

El enunciado debe indicar si los individuos inválidos se descartan, se reparan o reciben una penalización.

## 🌱 Población inicial

La población puede generarse aleatoriamente o mediante una construcción GRASP, según el ejercicio.

Cada construcción debe comenzar con los recursos y el estado originales del problema.

Si se exige una población sin clones, comprueba que puedan generarse suficientes individuos válidos distintos. Establece un límite de intentos y contempla qué hacer si no consigues completarla.

## 🏆 Reemplazo de la población

El reemplazo determina qué individuos pasan a la siguiente generación.

Cuando el ejercicio exija conservar los mejores individuos de la población actual y sus descendientes:

- Compara usando el objetivo y las prioridades del problema.
- Elimina clones si corresponde.
- Mantén el tamaño de población solicitado.
- Conserva las mejores soluciones disponibles.

La selección de padres y el reemplazo cumplen funciones diferentes: elegir un individuo para reproducirse no garantiza que permanezca en la siguiente generación.

Si el reemplazo conserva siempre la mejor solución disponible, su valor objetivo no debe empeorar entre generaciones.

## ⚙️ Interpretación de parámetros

Antes de implementar, identifica qué controla cada parámetro:

| Parámetro | Significado |
|---|---|
| Tamaño de población | Cantidad de individuos por generación. |
| Tasa de selección | Cantidad o proporción de padres seleccionados. |
| Probabilidad de cruce | Probabilidad de aplicar el casamiento a una pareja. |
| Punto de corte | Posición donde se combinan los segmentos de los padres. |
| Proporción de corte | Fracción de la longitud utilizada para determinar el punto de corte. |
| Probabilidad de mutación | Probabilidad de aplicar la modificación definida, por gen o por individuo. |
| Probabilidad de inversión | Probabilidad de aplicar la inversión definida. |
| Generaciones | Cantidad de ciclos de evolución. |

En algunos enunciados se utiliza “tasa de casamiento” con distintos significados. Identifica si se refiere a cuántos individuos se cruzan, a la probabilidad de cruce o a la proporción de genes heredados.

En varios ejercicios siempre se realiza el cruce. No confundas esa decisión con la posición de corte ni con la probabilidad de heredar un gen de cada padre.

## 🧪 Interpretación de resultados

Las salidas son **ejemplos de resultados posibles**, no respuestas que deban reproducirse exactamente.

Una semilla fija permite repetir pruebas en el mismo entorno. Los resultados también dependen del generador aleatorio y de la implementación.

Comprueba que:

- Los cromosomas puedan interpretarse correctamente.
- Los individuos aceptados respeten las restricciones.
- Las probabilidades de selección correspondan a los pesos.
- Los operadores respeten las reglas del enunciado.
- La población conserve el tamaño solicitado.
- La salida permita verificar el valor objetivo.

Para comparar configuraciones, realiza varias ejecuciones con diferentes semillas y registra los parámetros empleados.

Una sola ejecución no demuestra que una configuración sea mejor que otra. Encontrar una buena solución tampoco demuestra que sea óptima.

## 📝 Cómo trabajar los ejercicios

1. Lee el enunciado e identifica el objetivo y las restricciones.
2. Define qué representa cada gen.
3. Decide cómo evaluar y validar los individuos.
4. Determina cómo aplicar la ruleta y los operadores solicitados.
5. Implementa y comprueba cada componente.
6. Explica los resultados y las limitaciones.
7. Intenta resolver una variante cambiando alguna restricción u operador.

Consulta las pistas después de realizar tu propio intento. En los niveles intermedio y avanzado, procura justificar las decisiones que el enunciado deje abiertas.

## 🎓 Preparación para evaluaciones

Los ejercicios ofrecen práctica progresiva. Para comprobar tu preparación, resuelve también problemas sin pistas y con tiempo limitado.

Debes poder adaptar tu implementación cuando cambien:

- La representación cromosómica.
- Las restricciones y los recursos disponibles.
- La función objetivo.
- Las reglas de selección y emparejamiento.
- Los operadores y sus probabilidades.
- El tratamiento de individuos inválidos.
- La salida y los experimentos solicitados.

Respeta las técnicas, bibliotecas y condiciones permitidas por cada evaluación.

⬅️ [Volver al índice general](..)
