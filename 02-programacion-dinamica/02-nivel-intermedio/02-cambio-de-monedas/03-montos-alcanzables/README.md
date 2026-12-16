# 🧾 Montos Alcanzables

🟡 **Dificultad:** Intermedia · 🧠 **Técnica:** Bottom-Up (tabla 1D booleana) · ⏱️ **Tiempo:** O(n · suma) · 💾 **Espacio:** O(suma)

## 📝 Enunciado

Una caja chica tiene un conjunto de monedas, y **cada moneda solo se puede usar una vez**.

Dado un arreglo con las monedas disponibles, implementa una función que imprima **todos los montos** (desde 1 hasta la suma de todas las monedas) que se pueden entregar exactamente.

Debes resolverlo aplicando **programación dinámica**.

## 🧪 Ejemplo de ejecución

Para las monedas `{1, 4, 6}`, el programa debería imprimir:

Montos alcanzables: 1 4 5 6 7 10 11

Para las monedas `{2, 3, 3}` (hay dos monedas de 3), el programa debería imprimir:

Montos alcanzables: 2 3 5 6 8

## 🚧 Restricciones

- La solución debe utilizar programación dinámica ascendente (Bottom-Up), solo con iteraciones.
- Cada moneda se usa **como máximo una vez**; si una denominación aparece repetida, son monedas distintas.
- El tamaño del arreglo es la suma de todas las monedas más uno, y `dp[0] = true`.
- Para no reutilizar una moneda en la misma pasada, recorre los montos **de mayor a menor**.
- Complejidad temporal: O(n · suma), donde `n` es la cantidad de monedas.
- Complejidad espacial: O(suma).
- Debe imprimir el arreglo de soluciones parciales.

> 💡 Es el mismo [Subset Sum](../../01-subset-sum) que ya resolviste, pero en vez de preguntar por un objetivo, se leen **todas** las posiciones verdaderas del arreglo final.

⬅️ [Volver al índice](..)
