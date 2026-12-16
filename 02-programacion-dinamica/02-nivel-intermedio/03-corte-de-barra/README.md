# 🪚 Corte de Barra

🟡 **Dificultad:** Intermedia · 🧠 **Técnica:** Bottom-Up (tabla 1D) · ⏱️ **Tiempo:** O(n²) · 💾 **Espacio:** O(n)

## 📝 Enunciado

Un taller tiene una barra de metal de longitud `n` y una tabla de precios: `precio[i]` es lo que se paga por un trozo de longitud `i + 1`.

Implementa una función que calcule la **ganancia máxima** que se obtiene al cortar la barra en trozos de longitudes enteras (o al no cortarla). Se pueden obtener **varios trozos de la misma longitud**.

Debes resolverlo aplicando **programación dinámica**.

## 🧪 Ejemplo de ejecución

Para una barra de longitud `5` y los precios `{2, 5, 7, 8, 10}` (longitudes 1 a 5), el programa debería imprimir:

dp: 0 2 5 7 10 12 <br>
Ganancia maxima: 12

Una forma de lograrlo es cortar trozos de longitudes `2 + 2 + 1` (5 + 5 + 2). Vender la barra entera solo daría 10.

## 🚧 Restricciones

- La solución debe utilizar programación dinámica ascendente (Bottom-Up), solo con iteraciones.
- `dp[i]` es la ganancia máxima para una barra de longitud `i`, y `dp[0] = 0`.
- Para cada longitud `i`, prueba todos los primeros cortes `k` (de 1 a `i`): `precio[k - 1] + dp[i - k]`.
- Una misma longitud de trozo se puede usar **varias veces** (es una mochila con elementos ilimitados).
- Complejidad temporal: O(n²).
- Complejidad espacial: O(n).
- Debe imprimir el arreglo de soluciones parciales.

## 🎯 Reto extra

Imprime las longitudes de los trozos de la solución óptima, guardando en otro arreglo el primer corte elegido para cada longitud.

⬅️ [Volver al índice](..)
