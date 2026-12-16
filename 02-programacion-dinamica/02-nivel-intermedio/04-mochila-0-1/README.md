# 🎒 Mochila 0/1

🟡 **Dificultad:** Intermedia · 🧠 **Técnica:** Bottom-Up (matriz 2D) · ⏱️ **Tiempo:** O(n · W) · 💾 **Espacio:** O(n · W)

## 📝 Enunciado

Un viajero tiene una mochila que soporta como máximo `W` kilos y una lista de objetos, cada uno con un **peso** y un **valor**.

Implementa una función que calcule el **valor máximo** que puede llevar sin superar la capacidad. Cada objeto se lleva **entero o no se lleva** (de ahí el nombre 0/1) y hay uno solo de cada tipo.

Debes resolverlo aplicando **programación dinámica**.

## 🧪 Ejemplo de ejecución

Para una capacidad `W = 7` y los objetos:

| Objeto | Peso | Valor |
|--------|------|-------|
| 1 | 1 | 1 |
| 2 | 3 | 4 |
| 3 | 4 | 5 |
| 4 | 5 | 7 |

el programa debería imprimir:

```
0  0  0  0  0  0  0  0
0  1  1  1  1  1  1  1
0  1  1  4  5  5  5  5
0  1  1  4  5  6  6  9
0  1  1  4  5  7  8  9
Valor maximo: 9
```

La mejor opción es llevar los objetos 2 y 3 (peso 7, valor 9). El objeto 4 es el de mayor valor, pero junto con el objeto 1 solo suma 8.

## 🚧 Restricciones

- La solución debe utilizar programación dinámica ascendente (Bottom-Up), solo con iteraciones.
- `dp[i][j]` es el valor máximo usando los primeros `i` objetos con capacidad `j`.
- Para cada objeto hay dos opciones: **no llevarlo** (`dp[i - 1][j]`) o **llevarlo** si cabe (`dp[i - 1][j - peso] + valor`).
- Cada objeto se usa **como máximo una vez**.
- Complejidad temporal: O(n · W), donde `n` es la cantidad de objetos.
- Complejidad espacial: O(n · W).
- Debe imprimir la matriz de soluciones parciales.

## 🎯 Reto extra

Recorre la matriz desde `dp[n][W]` hacia atrás para imprimir **qué objetos** se eligieron. Después, compara tu resultado con el de la [mochila con GRASP](../../../04-metaheuristicas/02-nivel-intermedio): la programación dinámica garantiza el óptimo, pero su tabla crece con `W`.

⬅️ [Volver al índice](..)
