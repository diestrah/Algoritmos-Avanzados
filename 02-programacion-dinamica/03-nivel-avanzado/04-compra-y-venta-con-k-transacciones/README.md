# 💱 Compra y Venta con K Transacciones

🔴 **Dificultad:** Avanzada · 🧠 **Técnica:** Bottom-Up (matriz 2D) · ⏱️ **Tiempo:** O(k · n²) · 💾 **Espacio:** O(k · n)

## 📝 Enunciado

Un comerciante conoce el precio de un producto durante `n` días y quiere hacer **como máximo `k` transacciones**. Una transacción es comprar un día y vender un día posterior.

No puede tener más de una unidad a la vez: debe vender antes de volver a comprar, así que las transacciones **no se cruzan**. Además, no puede vender y volver a comprar el mismo día.

Implementa una función que calcule la **ganancia máxima**.

Debes resolverlo aplicando **programación dinámica**.

## 🧪 Ejemplo de ejecución

Para los precios `{7, 2, 5, 3, 8, 4, 9}` (días 1 a 7) y `k = 2`, el programa debería imprimir:

```
k\dia  1   2   3   4   5   6   7
0      0   0   0   0   0   0   0
1      0   0   3   3   6   6   7
2      0   0   3   3   8   8  11
Ganancia maxima con 2 transacciones: 11
```

Con 2 transacciones, lo mejor es comprar el día 2 y vender el día 5 (8 − 2 = 6), y luego comprar el día 6 y vender el día 7 (9 − 4 = 5).

Con `k = 1`, la respuesta es la fila 1: comprar el día 2 y vender el día 7, con ganancia 7.

## 🚧 Restricciones

- La solución debe utilizar programación dinámica ascendente (Bottom-Up), solo con iteraciones.
- `dp[t][d]` es la ganancia máxima usando como máximo `t` transacciones hasta el día `d`.
- En el día `d` hay dos opciones:
  - no vender ese día: `dp[t][d - 1]`;
  - vender ese día habiendo comprado un día `m < d`: `precio[d] - precio[m] + dp[t - 1][m - 1]`.
- La fila `t = 0` y la columna del primer día valen 0.
- Complejidad temporal: O(k · n²).
- Complejidad espacial: O(k · n).
- Debe imprimir la matriz de soluciones parciales.

## 🎯 Reto extra

Guarda el mejor valor de `dp[t - 1][m - 1] - precio[m]` mientras avanzas en `d`: así evitas el bucle sobre `m` y la complejidad baja a O(k · n).

⬅️ [Volver al índice](..)
