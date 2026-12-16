# 📦 Apilar Cajas

🔴 **Dificultad:** Avanzada · 🧠 **Técnica:** Ordenamiento + Bottom-Up (tabla 1D) · ⏱️ **Tiempo:** O(n²) · 💾 **Espacio:** O(n)

## 📝 Enunciado

Un almacén quiere formar la **torre más alta posible** con cajas en forma de paralelepípedo. Cada tipo de caja tiene tres medidas y hay **tantas copias como se necesiten** de cada tipo.

Reglas:

- Una caja se puede **rotar**: cualquiera de sus tres medidas puede ser la altura, y las otras dos forman la base.
- Una caja solo puede ir encima de otra si las **dos medidas de su base son estrictamente menores** que las de la base de abajo (comparando lado mayor con lado mayor y lado menor con lado menor).

Implementa una función que calcule la **altura máxima** de la torre.

Debes resolverlo aplicando **programación dinámica**.

## 🧪 Ejemplo de ejecución

Para las cajas `{2, 3, 4}`, `{1, 1, 5}` y `{3, 5, 6}`, el programa debería imprimir las 9 rotaciones ordenadas de mayor a menor área de base, con su valor en el arreglo de soluciones:

```
Base 6x5  altura 3  dp = 3
Base 6x3  altura 5  dp = 5
Base 5x3  altura 6  dp = 9
Base 4x3  altura 2  dp = 5
Base 4x2  altura 3  dp = 12
Base 3x2  altura 4  dp = 13
Base 5x1  altura 1  dp = 6
Base 5x1  altura 1  dp = 6
Base 1x1  altura 5  dp = 18
Altura maxima: 18
```

La torre de altura 18 es, de abajo hacia arriba: base 6x5 (altura 3), base 5x3 (altura 6), base 3x2 (altura 4) y base 1x1 (altura 5). Las dos primeras son copias rotadas de la misma caja.

## 🚧 Restricciones

- La solución debe utilizar programación dinámica ascendente (Bottom-Up), solo con iteraciones.
- Genera las **3 rotaciones** de cada caja, guardando la base como (lado mayor, lado menor).
- Ordena las rotaciones de **mayor a menor área de base**: así, una caja que puede ir encima de otra siempre aparece después.
- `dp[i]` es la altura de la torre más alta que tiene a la rotación `i` **en la cima**.
- La respuesta es el **máximo** del arreglo `dp`.
- Complejidad temporal: O(n²), donde `n` es la cantidad de rotaciones (3 por caja).
- Complejidad espacial: O(n).
- Debe imprimir el arreglo de soluciones parciales.

> 💡 Es la [subsecuencia creciente más larga](../../02-nivel-intermedio/05-subsecuencia-creciente-mas-larga) disfrazada: en vez de sumar 1, se suma la altura, y "menor que" pasa a ser "cabe encima de".

## 🎯 Reto extra

Agrega un **peso** a cada caja y la regla de que una caja no puede ir sobre otra más liviana. Solo cambia la condición que compara dos rotaciones.

⬅️ [Volver al índice](..)
