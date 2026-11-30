# 🏭 Selección de Tareas sin Solapamientos

🟡 **Dificultad:** Intermedia · 🧠 **Técnica:** Algoritmo genético · 📐 **Representación:** Cromosoma binario

## 📝 Enunciado

Una línea de producción dispone de una única máquina para ejecutar un conjunto de tareas. Cada tarea tiene una hora de inicio, una hora de fin y un beneficio.

Los horarios están fijados: las tareas no pueden adelantarse, retrasarse ni interrumpirse. La máquina solo puede ejecutar una tarea a la vez.

Debes seleccionar la **mayor beneficio considerando que las tareas no se solapen**. Una tarea puede comenzar exactamente cuando termina otra.

Representa cada individuo mediante un cromosoma binario con un gen por tarea:

- `1`: la tarea se selecciona.
- `0`: la tarea no se selecciona.

Desarrolla un algoritmo genético que encuentre una buena selección.

## 📊 Datos de prueba

Se tienen ocho tareas:

| Tarea | Hora de inicio | Hora de fin | Beneficio |
|---|---:|---:|---:|
| J1 | 0 | 3 | 35 |
| J2 | 1 | 4 | 50 |
| J3 | 3 | 6 | 40 |
| J4 | 2 | 5 | 45 |
| J5 | 5 | 8 | 60 |
| J6 | 6 | 9 | 70 |
| J7 | 7 | 10 | 55 |
| J8 | 9 | 12 | 30 |

Con los parámetros:

```text
Tamaño de población: 4
Generaciones: 100
Tasa de selección: 0.8
Tasa de mutación: 0.1
```

Una posible salida es:

```text
Mejor cromosoma encontrado: 0 0 1 1 0 1 0 1

Tareas seleccionadas:
J3 | Inicio: 3 | Fin:  6
J4 | Inicio: 2 | Fin:  5
J6 | Inicio: 6 | Fin:  9
J8 | Inicio: 9 | Fin: 12

Cantidad de tareas: 4
Beneficio total: 185
```

El cromosoma conserva el orden original de las tareas. La selección se muestra ordenada por hora de inicio.

Este ejemplo permite comprobar la interpretación del problema; no es una salida que deba reproducirse en todas las ejecuciones.

## ⚙️ Condiciones de implementación

- Genera una población inicial aleatoria, válida y sin clones.
- Considera inválida una selección vacía o que contenga tareas solapadas.
- Selecciona padres mediante selección por ruleta.
- Aplica cruce uniforme, generando un hijo por cada pareja ordenada de índices distintos del vector de padres.
- Cada gen se hereda de cualquiera de los dos padres con probabilidad `0.5`.
- Independientemente del cruce, genera una versión mutada de cada padre mediante `round(cantidadGenes × TASA_MUTACION)` intentos de negación de un bit elegido al azar. Las posiciones pueden repetirse.
- Conserva los padres originales y valida cada candidato después de completar el operador correspondiente.
- Descarta los candidatos inválidos sin repararlos ni generar sustitutos.
- Forma la siguiente generación conservando los mejores individuos de la población actual y los candidatos válidos, después de eliminar clones.
- En caso de empate en cantidad de tareas, puedes conservar cualquier orden.
- Mantén el tamaño de población y ejecuta todas las generaciones indicadas.
- No se requiere aplicar inversión.
- No se permite sustituir el algoritmo genético por un algoritmo voraz, fuerza bruta, backtracking ni programación dinámica.

## 🚧 Suposiciones

- Hay al menos dos tareas.
- Cada tarea tiene una hora de inicio menor que su hora de fin.
- Las horas son enteros no negativos y los beneficios son enteros positivos.
- Cada tarea puede seleccionarse como máximo una vez.
- Existen suficientes selecciones válidas distintas para completar la población solicitada.
- Los parámetros de selección producen al menos dos padres.

El algoritmo busca buenas selecciones, pero **no garantiza encontrar la mayor cantidad posible de tareas en las generaciones indicadas**.

⬅️ [Volver al nivel intermedio](..)