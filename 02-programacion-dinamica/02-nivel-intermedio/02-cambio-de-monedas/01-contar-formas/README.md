# 🔢 Contar Formas de Dar el Cambio

🟡 **Dificultad:** Intermedia · 🧠 **Técnica:** Bottom-Up (tabla 1D) · ⏱️ **Tiempo:** O(n · monto) · 💾 **Espacio:** O(monto)

## 📝 Enunciado

Una máquina expendedora dispone de monedas de varias denominaciones y tiene una **cantidad ilimitada** de cada una.

Dado un arreglo con las denominaciones y un monto, implementa una función que calcule **de cuántas formas distintas** se puede entregar exactamente ese monto.

Dos formas son iguales si usan las mismas monedas, sin importar el orden: `{1, 2, 2}` y `{2, 1, 2}` cuentan como una sola forma.

Debes resolverlo aplicando **programación dinámica**.

## 🧪 Ejemplo de ejecución

Para las monedas `{1, 2, 5}` y el monto `5`, el programa debería imprimir:

dp: 1 1 2 2 3 4 <br>
Formas de dar 5: 4

Las cuatro formas son `{5}`, `{2, 2, 1}`, `{2, 1, 1, 1}` y `{1, 1, 1, 1, 1}`.

Para las monedas `{2, 5, 10}` y el monto `3`, el programa debería imprimir:

dp: 1 0 1 0 <br>
Formas de dar 3: 0

## 🚧 Restricciones

- La solución debe utilizar programación dinámica ascendente (Bottom-Up), solo con iteraciones.
- Cada denominación se puede usar **tantas veces como se quiera**.
- `dp[0] = 1`: hay una sola forma de dar 0, no entregar ninguna moneda.
- El bucle externo recorre las **monedas** y el interno los **montos**; si los inviertes, contarás también los órdenes distintos.
- Complejidad temporal: O(n · monto), donde `n` es la cantidad de denominaciones.
- Complejidad espacial: O(monto).
- Debe imprimir el arreglo de soluciones parciales.

⬅️ [Volver al índice](..)
