# 💼 Asignación de Tareas a Agentes con Presupuesto

🔴 **Dificultad:** Avanzada · 🧠 **Técnica:** GRASP construcción y algoritmo genético · 📐 **Representación:** Vector de asignaciones enteras

## 📝 Enunciado

Una empresa dispone de varios agentes para realizar un conjunto de tareas. Asignar una tarea a un agente genera una ganancia y consume parte del presupuesto de ese agente.

Cada tarea puede asignarse a un único agente o quedar sin asignar. Un agente puede realizar varias tareas, siempre que no supere su presupuesto. No es obligatorio utilizar todos los agentes.

La empresa desea **maximizar la ganancia total**.

Represente cada individuo mediante un vector de enteros, donde cada posición corresponde a una tarea:

- `0`: tarea sin asignar.
- `1` a `cantidadAgentes`: identificador del agente asignado.

Desarrolle un algoritmo genético cuya población inicial se genere mediante **GRASP, utilizando únicamente la fase de construcción**. El criterio greedy será la relación entre la ganancia y el costo de cada posible asignación.

## 📊 Datos de prueba

Para seis tareas y tres agentes, los costos son:

| Agente / Tarea | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|---:|---:|
| 1 | 4 | 6 | 5 | 3 | 7 | 4 |
| 2 | 5 | 4 | 6 | 5 | 3 | 6 |
| 3 | 6 | 5 | 3 | 4 | 5 | 2 |

Las ganancias son:

| Agente / Tarea | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|---:|---:|
| 1 | 12 | 15 | 10 | 9 | 14 | 8 |
| 2 | 10 | 12 | 15 | 10 | 12 | 11 |
| 3 | 11 | 10 | 12 | 11 | 10 | 8 |

Los presupuestos disponibles son:

```text
Agente 1: 8
Agente 2: 7
Agente 3: 6
```

Considere los siguientes parámetros:

```text
Tamaño de población: 10
Generaciones: 100
Alfa de construcción GRASP: 0.3
Tasa de selección: 0.8
Tasa de mutación: 0.3
```

## 📋 Se pide

Implemente el algoritmo considerando:

a) Generación de una población inicial factible y sin clones mediante construcción GRASP, favoreciendo las asignaciones con mayor relación ganancia/costo.

b) Función de evaluación y selección de padres mediante ruleta con acumulados y con reemplazo.

c) Operador de casamiento uniforme.

d) Operador de mutación que sustituya una asignación por otro valor permitido distinto del actual, incluyendo la posibilidad de dejar una tarea sin asignar.

e) Detección de aberraciones y eliminación de clones.

f) Reemplazo que mantenga el tamaño de población y conserve las mejores soluciones disponibles.

El casamiento y la mutación se aplicarán independientemente sobre los padres seleccionados, siguiendo las convenciones del repositorio. La tasa de mutación determina `round(cantidadTareas × TASA_MUTACION)` intentos por padre. No se requiere implementar inversión.

Las tareas sin asignar no consumen presupuesto ni generan ganancias. Una asignación que exceda el presupuesto de algún agente es inválida; una ganancia cero, por sí sola, no implica invalidez. Contemple cómo proceder si la suma de pesos de la ruleta fuera cero.

Al finalizar las 100 generaciones, muestre el mejor cromosoma encontrado, las asignaciones, las tareas pendientes, el presupuesto utilizado y restante por agente y la ganancia total.

## 🖥️ Ejemplo de resultado

La siguiente asignación es factible:

```text
Cromosoma: 1 2 3 1 2 3

Asignaciones:
Tarea 1 -> Agente 1
Tarea 2 -> Agente 2
Tarea 3 -> Agente 3
Tarea 4 -> Agente 1
Tarea 5 -> Agente 2
Tarea 6 -> Agente 3

Presupuestos:
Agente 1: usado 7 de 8 | Restante: 1
Agente 2: usado 7 de 7 | Restante: 0
Agente 3: usado 5 de 6 | Restante: 1

Tareas sin asignar: Ninguna
Ganancia total: 65
```

Este ejemplo permite comprobar la interpretación del problema; no constituye una salida obligatoria ni una garantía de
optimalidad.

## 🌱 Generación de la población inicial mediante GRASP

Cada construcción GRASP generará un individuo de la población inicial. Utiliza únicamente la fase de construcción, 
sin búsqueda local.

Para construir un individuo:

1. Inicializa todas las tareas como no asignadas y copia los presupuestos originales de los agentes.
2. Forma los candidatos `(tarea, agente)` considerando únicamente tareas aún no asignadas cuyo costo quepa en el presupuesto restante del agente.
3. Evalúa cada candidato mediante la relación:

   ```text
   criterio = ganancia / costo
   ```

   Utiliza división decimal.

4. Identifica el menor y el mayor criterio entre los candidatos factibles y construye la lista restringida de candidatos:

   ```text
   umbral = criterioMaximo - alfa × (criterioMaximo - criterioMinimo)

   RCL = candidatos con criterio >= umbral
   ```

5. Selecciona aleatoriamente un candidato de la RCL, asigna la tarea y descuenta su costo del presupuesto del agente.
6. Actualiza los candidatos factibles y repite hasta que no existan más asignaciones posibles. Las tareas pendientes conservarán el valor `0`.

Repite la construcción desde cero para obtener nuevos individuos. Rechaza los cromosomas repetidos hasta completar la población solicitada.

Cada construcción debe comenzar con los presupuestos originales, sin conservar asignaciones ni gastos de la construcción anterior.

Para evitar un ciclo indefinido si no consigues suficientes individuos distintos, establece un límite de intentos e informa si no se pudo completar la población.

GRASP aporta soluciones iniciales factibles y el algoritmo genético explora nuevas asignaciones. La combinación **no garantiza encontrar la ganancia óptima**.

⬅️ [Volver al nivel avanzado](..)