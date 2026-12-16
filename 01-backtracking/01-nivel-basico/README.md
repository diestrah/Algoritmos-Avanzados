# 🟢 Nivel básico

Este nivel se enfoca en generar soluciones aplicando el patrón **hacer, explorar y deshacer**.

## 🎯 Objetivos

Al finalizar este nivel deberías poder:

- generar subconjuntos, permutaciones y combinaciones
- identificar el caso base de una recursión con backtracking
- aplicar podas simples para descartar caminos inválidos

## 📚 Ejercicios

| # | Ejercicio | Habilidad nueva | Complejidad | Relacionado con |
|---|-----------|-----------------|-------------|-----------------|
| 1 | [💾 Generar cadenas binarias](01-generar-cadenas-binarias) | Elegir entre dos opciones en cada posición | O(n · 2ⁿ) | Lab 1: 2024-1 (P2), 2023-1 (P2) |
| 2 | [🔀 Generar permutaciones](02-generar-permutaciones) | Marcar los elementos ya usados | O(n² · n!) | Examen 1: 2026-1 (P1), 2025-1 (P1); Lab 2: 2020-2 (P1) |
| 3 | [🎯 Generar combinaciones](03-generar-combinaciones) | Avanzar desde un índice para no repetir | O(k · C(n, k)) | Lab 2: 2016-2 (P1); Lab 5: 2019-2 (P4) |
| 4 | [➕ Suma objetivo](04-suma-objetivo) | Podar cuando la suma se pasa | O(n · 2ⁿ) | Examen 1: 2026-2 (P1); Lab 1: 2026-1 (P1), 2024-1 (P1), 2021-2 (P1), 2021-1 (P2), 2018-2 (P1); Lab 5: 2020-1 (P1), 2019-2 (P2) |
| 5 | [🪙 Cambio de monedas](05-cambio-de-monedas) | Reutilizar un elemento varias veces | Exponencial | Examen 1: 2024-1 (P2); Lab 3: 2016-1 (P2) |
| 6 | [🌳 Imprimir subconjuntos](06-imprimir-subconjuntos) | Incluir o excluir cada elemento | O(n · 2ⁿ) | Lab 1: 2024-2 (P1), 2023-2 (P1, P2), 2021-2 (P2), 2020-2 (P1, P2), 2019-1 (P1), 2016-1 (P2); Lab 3: 2018-2 (P2); Lab 5: 2019-2 (P3) |
| 7 | [🧩 Generar paréntesis válidos](07-generar-parentesis-validos) | Podar estados que ya no pueden ser válidos | O(4ⁿ / √n) | Examen 1: 2024-2 (P2); Lab 5: 2021-2 (P1) |

> Los ciclos anteriores a 2024 corresponden al curso INF263 Algoritmia (en C, con otro temario).

## ➡️ Siguiente nivel

[Nivel intermedio](../02-nivel-intermedio)

<br>
