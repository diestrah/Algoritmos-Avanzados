# 🎨 Franjas de Colores

🔴 **Dificultad:** Avanzada · 🧠 **Técnica:** Bottom-Up (tabla de estados) · ⏱️ **Tiempo:** O(n · c²) · 💾 **Espacio:** O(n · c)

## 📝 Enunciado

Se quiere pintar una cerca formada por `n` franjas verticales usando tres colores: **verde (V)**, **amarillo (A)** y **negro (N)**. Se deben cumplir estas reglas:

- Dos franjas consecutivas **no pueden tener el mismo color**.
- Después de una franja **negra** solo puede venir una franja **verde**.

Implementa una función que calcule **de cuántas formas distintas** se puede pintar la cerca.

Debes resolverlo aplicando **programación dinámica**.

## 🧪 Ejemplo de ejecución

Para `n = 2` hay 5 formas: `VA`, `VN`, `AV`, `AN` y `NV` (`NA` no cumple la segunda regla).

Para `n = 4`, el programa debería imprimir:

```
       V   A   N
n=1    1   1   1
n=2    2   1   2
n=3    3   2   3
n=4    5   3   5
Formas de pintar 4 franjas: 13
```

Para `n = 10`, la respuesta es `233`.

## 🚧 Restricciones

- La solución debe utilizar programación dinámica ascendente (Bottom-Up), solo con iteraciones.
- `dp[i][color]` es la cantidad de formas de pintar `i` franjas **terminando** en ese color.
- Antes de programar, escribe para cada color **desde qué colores se puede llegar** a él.
- La respuesta es la suma de la última fila.
- Usa `long long`: los valores crecen muy rápido.
- Complejidad temporal: O(n · c²), donde `c = 3` es la cantidad de colores.
- Complejidad espacial: O(n · c).
- Debe imprimir la matriz de soluciones parciales.

## 🎯 Reto extra

Cambia las reglas: por ejemplo, que el amarillo siempre deba estar **entre** una franja verde y una negra. Necesitarás recordar más de una franja anterior, así que piensa qué información adicional debe tener el estado.

⬅️ [Volver al índice](..)
