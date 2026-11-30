# 💼 Selección de un Portafolio de Activos

🟡 **Dificultad:** Intermedia · 🧠 **Técnica:** Algoritmo genético · 📐 **Representación:** Cromosoma binario

## 📝 Enunciado

Una empresa dispone de un presupuesto para invertir en un conjunto de activos. Cada activo tiene un precio actual de compra y dos posibles precios futuros: uno optimista y otro pesimista.

La empresa desea seleccionar un portafolio que **maximice la ganancia potencial total menos la pérdida potencial total**, sin superar el presupuesto disponible.

La ganancia potencial corresponde al incremento de valor respecto al precio actual en el escenario optimista. La pérdida potencial corresponde a la disminución de valor respecto al precio actual en el escenario pesimista.

Cada activo puede comprarse como máximo una vez. No se permite un portafolio vacío.

Desarrolla un algoritmo genético con representación binaria que encuentre un buen portafolio.

## 📊 Datos de prueba

Presupuesto disponible: **300**.

| Activo | Precio actual | Precio optimista | Precio pesimista |
|---|---:|---:|---:|
| 1 | 100 | 150 | 80 |
| 2 | 120 | 180 | 100 |
| 3 | 80 | 110 | 70 |
| 4 | 150 | 230 | 120 |
| 5 | 90 | 140 | 75 |
| 6 | 110 | 160 | 90 |

Con los  parámetros:
```
Tamaño de población: 6 
Generaciones: 100
Tasa de selección: 0.8 
Tasa de mutación: 0.1 
Punto de corte: 0.5
```

Una posible salida es:
```text
Mejor cromosoma encontrado: 0 1 1 0 1 0
Activos seleccionados: 2 3 5

Presupuesto: 300
Costo actual: 290
Valor optimista: 430
Valor pesimista: 245
Ganancia potencial: 140
Perdida potencial: 45
Fitness: 95
Presupuesto restante: 10
```

Este ejemplo permite comprobar la interpretación del objetivo; no representa necesariamente el mejor portafolio ni una salida que deba reproducirse.

## ⚙️ Condiciones de implementación

- Representa cada portafolio mediante un cromosoma con un bit por activo.
- Genera una población inicial aleatoria, válida y sin clones.
- Selecciona padres mediante ruleta con fitness acumulados y con reemplazo.
- Aplica punto de corte. Generas un hijo con los segmentos finales de los padres.
- Independientemente del cruce, genera una versión mutada de cada padre. Realiza `round(cantidadGenes × TASA_MUTACION)` intentos; en cada uno, niega un bit elegido al azar. Las posiciones pueden repetirse.
- Los operadores deben trabajar sobre copias y conservar los padres originales.
- Descarta los candidatos inválidos después de completar el operador correspondiente, sin repararlos ni generar sustitutos.
- Forma la siguiente generación con los mejores individuos de la población actual y los candidatos válidos, eliminando clones.
- En caso de empate de evaluación, prioriza el portafolio de menor costo actual.
- Mantén el tamaño de población y ejecuta todas las generaciones indicadas.
- No se requiere aplicar inversión.
- No se permite resolver mediante fuerza bruta, backtracking ni programación dinámica.

## 🚧 Suposiciones

- Hay al menos dos activos.
- Los precios y el presupuesto son enteros positivos.
- Para cada activo, el precio pesimista no supera al actual y el actual no supera al optimista.
- La ganancia potencial de cada activo es estrictamente mayor que su pérdida potencial.
- Existen suficientes portafolios válidos distintos para completar la población solicitada.

El algoritmo busca buenas soluciones, pero **no garantiza encontrar el óptimo**. Los escenarios optimista y pesimista son datos del ejercicio, no probabilidades de ocurrencia.

⬅️ [Volver al nivel intermedio](..)