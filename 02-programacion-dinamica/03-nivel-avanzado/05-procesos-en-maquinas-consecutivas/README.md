# 🏭 Procesos en Máquinas Consecutivas

🔴 **Dificultad:** Avanzada · 🧠 **Técnica:** Bottom-Up (matriz 2D) · ⏱️ **Tiempo:** O(n · m) · 💾 **Espacio:** O(n · m)

## 📝 Enunciado

Una línea de producción tiene `n` procesos que deben ejecutarse **en orden** y `m` máquinas, también en orden. Los procesos se reparten en **bloques consecutivos**: la máquina 1 ejecuta los primeros procesos, la máquina 2 el bloque siguiente, y así hasta la máquina `m`.

- Cada máquina debe ejecutar **al menos un proceso**.
- Cada proceso se ejecuta exactamente una vez.
- `costo[i][j]` es el costo de ejecutar el proceso `i` en la máquina `j`; un valor `-1` indica que esa máquina **no puede** ejecutar ese proceso.

Implementa una función que calcule el **costo mínimo total**, o que informe que no existe un reparto válido.

Debes resolverlo aplicando **programación dinámica**.

## 🧪 Ejemplo de ejecución

Para `n = 5` procesos, `m = 3` máquinas y la matriz de costos:

| Proceso | Máquina 1 | Máquina 2 | Máquina 3 |
|---------|-----------|-----------|-----------|
| 1 | 4 | 6 | -1 |
| 2 | 3 | 5 | 2 |
| 3 | -1 | 4 | 6 |
| 4 | 7 | 2 | 3 |
| 5 | 5 | -1 | 1 |

el programa debería imprimir (`-1` marca un estado imposible):

```
 4  -1  -1
 7   9  -1
-1  11  15
-1  13  14
-1  -1  14
Costo minimo total: 14
```

El reparto óptimo es: máquina 1 → procesos 1 y 2 (4 + 3), máquina 2 → procesos 3 y 4 (4 + 2), máquina 3 → proceso 5 (1).

Si el proceso 1 no se puede ejecutar en la máquina 1, ningún reparto es válido y el programa debería imprimir:

No es posible completar la fabricacion

## 🚧 Restricciones

- La solución debe utilizar programación dinámica ascendente (Bottom-Up), solo con iteraciones.
- `dp[i][j]` es el costo mínimo de ejecutar los procesos 1 a `i` de modo que el proceso `i` quede en la máquina `j`.
- El proceso `i` en la máquina `j` puede venir de dos estados:
  - el proceso `i - 1` también estaba en la máquina `j` (el bloque continúa): `dp[i - 1][j]`;
  - el proceso `i - 1` estaba en la máquina `j - 1` (empieza un bloque nuevo): `dp[i - 1][j - 1]`.
- Un estado con un proceso incompatible, o al que no se puede llegar, vale infinito.
- La respuesta es `dp[n][m]`: el último proceso debe terminar en la última máquina.
- Complejidad temporal: O(n · m).
- Complejidad espacial: O(n · m).
- Debe imprimir la matriz de soluciones parciales.

## 🎯 Reto extra

Imprime qué procesos ejecuta cada máquina, recorriendo la matriz desde `dp[n][m]` hacia atrás.

⬅️ [Volver al índice](..)
