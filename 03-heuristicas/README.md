# 🧭 Heurísticas

Una **heurística** es una regla práctica que encuentra una **buena solución rápidamente**, sin garantizar que sea la óptima. En estos ejercicios, la regla es un **criterio voraz**: en cada paso se toma la mejor decisión local, sin retroceder.

## 🎯 Objetivos

Al finalizar estos ejercicios deberías poder:

- plantear una regla voraz para un problema
- ordenar o priorizar los datos según el criterio elegido
- representar los problemas con vectores y matrices
- comparar la solución voraz con la óptima y reconocer cuándo no coinciden
- analizar la complejidad de una solución voraz

## 📚 Ejercicios

| # | Ejercicio | Habilidad nueva | Regla heurística | Dificultad | Relacionado con |
|---|-----------|-----------------|------------------|------------|-----------------|
| 1 | [🪙 Cambio de monedas voraz](01-cambio-de-monedas) | Aplicar un criterio voraz sin retroceder | Elegir la mayor denominación que quepa | 🟢 Básica | Lab 2: 2025-2 (P3) |
| 2 | [🎒 Mochila 0/1 por densidad](02-mochila) | Ordenar por una razón entre dos atributos | Priorizar mayor valor por unidad de peso | 🟡 Intermedia | Lab 3: 2026-1 (P1), 2024-1 (P2) |
| 3 | [🛠️ Asignación de tareas a máquinas](03-asignacion-de-tareas) | Repartir trabajo entre varios recursos | Asignar las tareas largas a la máquina menos cargada | 🟡 Intermedia | Examen 1: 2026-1 (P3), 2025-2 (P3), 2025-1 (P3), 2024-1 (P3) |
| 4 | [🧳 Viajante por vecino más cercano](04-viajante-por-vecino-mas-cercano) | Construir un recorrido paso a paso | Visitar la ciudad no visitada más próxima | 🟡 Intermedia | Lab 3: 2026-2 (P1), 2026-1 (P2), 2024-1 (P1) |
| 5 | [✂️ Corte en una dimensión](05-corte-en-una-dimension) | Distribuir piezas entre contenedores | Cortar primero la pieza de mayor valor por unidad de longitud | 🟡 Intermedia | Examen 1: 2024-1 (P3) |
| 6 | [🎨 Coloreo voraz de grafos](06-coloreo-voraz-de-grafos) | Respetar conflictos entre vecinos | Asignar a cada vértice el menor color disponible entre sus vecinos ya coloreados | 🔴 Avanzada | Examen 1: 2026-2 (P3) |

> "Relacionado con" indica las preguntas de evaluaciones pasadas que se resuelven con la misma idea. Lab 2: 2025-2 (P3) se resolvía con programación dinámica: compáralo con la solución voraz para ver cuándo falla.

## ⚠️ Recuerda

Una heurística voraz **no siempre encuentra la solución óptima**. Prueba cada ejercicio con varios casos y compara tu resultado con el mejor posible.
<br>
⬅️ [Volver al índice](..)
