# 📈 Subsecuencia Creciente Más Larga

🟡 **Dificultad:** Intermedia · 🧠 **Técnica:** Bottom-Up (tabla 1D) · ⏱️ **Tiempo:** O(n²) · 💾 **Espacio:** O(n)

## 📝 Enunciado

Dado un arreglo de enteros, implementa una función que calcule la longitud de la **subsecuencia estrictamente creciente más larga**.

Una subsecuencia se obtiene eliminando cero o más elementos **sin cambiar el orden** de los que quedan; a diferencia de una subcadena, sus elementos no tienen que estar juntos.

Debes resolverlo aplicando **programación dinámica**.

## 🧪 Ejemplo de ejecución

Para el arreglo `{10, 9, 2, 5, 3, 7, 101, 18}`, el programa debería imprimir:

dp: 1 1 1 2 2 3 4 4 <br>
Longitud maxima: 4

Una subsecuencia de longitud 4 es `{2, 3, 7, 18}` (otra es `{2, 5, 7, 101}`).

## 🚧 Restricciones

- La solución debe utilizar programación dinámica ascendente (Bottom-Up), solo con iteraciones.
- `dp[i]` es la longitud de la subsecuencia creciente más larga que **termina** en la posición `i`; inicialmente vale 1.
- Para cada `i`, revisa todos los `j < i` con `a[j] < a[i]` y toma el mejor `dp[j] + 1`.
- La respuesta es el **máximo** de todo el arreglo `dp`, no necesariamente `dp[n - 1]`.
- Complejidad temporal: O(n²).
- Complejidad espacial: O(n).
- Debe imprimir el arreglo de soluciones parciales.

## 🎯 Reto extra

Cambia la condición `a[j] < a[i]` por `a[i] - a[j] == 1` o `|a[i] - a[j]| == 1`: la estructura del algoritmo es la misma y solo cambia qué elementos pueden ir antes.

⬅️ [Volver al índice](..)
