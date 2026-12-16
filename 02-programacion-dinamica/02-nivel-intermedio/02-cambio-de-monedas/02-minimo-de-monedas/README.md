# 📉 Mínimo de Monedas

🟡 **Dificultad:** Intermedia · 🧠 **Técnica:** Bottom-Up (tabla 1D) · ⏱️ **Tiempo:** O(n · monto) · 💾 **Espacio:** O(monto)

## 📝 Enunciado

Un cajero cuenta con una **cantidad ilimitada** de monedas de varias denominaciones.

Dado un arreglo con las denominaciones y un monto, implementa una función que calcule la **menor cantidad de monedas** necesaria para entregar exactamente ese monto. Si no es posible entregarlo, la función debe retornar `-1`.

Debes resolverlo aplicando **programación dinámica**.

## 🧪 Ejemplo de ejecución

Para las monedas `{1, 3, 4}` y el monto `6`, el programa debería imprimir:

dp: 0 1 2 1 1 2 2 <br>
Minimo de monedas para 6: 2

La respuesta es `{3, 3}`. Un algoritmo voraz que siempre toma la moneda más grande elegiría `{4, 1, 1}` (3 monedas): este ejemplo muestra por qué aquí hace falta programación dinámica.

Para las monedas `{2, 5}` y el monto `3`, el programa debería imprimir:

dp: 0 -1 1 -1 <br>
Minimo de monedas para 3: -1

## 🚧 Restricciones

- La solución debe utilizar programación dinámica ascendente (Bottom-Up), solo con iteraciones.
- Cada denominación se puede usar **tantas veces como se quiera**.
- `dp[0] = 0`, y los montos que todavía no se pueden formar deben marcarse con un valor especial (por ejemplo, infinito) que se imprime como `-1`.
- Para cada monto `j`, `dp[j]` es el mínimo de `dp[j - moneda] + 1` entre las monedas que caben.
- Complejidad temporal: O(n · monto), donde `n` es la cantidad de denominaciones.
- Complejidad espacial: O(monto).
- Debe imprimir el arreglo de soluciones parciales.

## 🎯 Reto extra

Imprime también **qué monedas** forman la solución óptima, guardando en otro arreglo la última moneda usada para cada monto.

⬅️ [Volver al índice](..)
