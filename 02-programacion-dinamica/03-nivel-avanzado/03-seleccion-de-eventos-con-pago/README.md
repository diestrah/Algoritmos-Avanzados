# 🎤 Selección de Eventos con Pago

🔴 **Dificultad:** Avanzada · 🧠 **Técnica:** Ordenamiento + Bottom-Up (tabla 1D) · ⏱️ **Tiempo:** O(n²) · 💾 **Espacio:** O(n)

## 📝 Enunciado

Un estudio de grabación recibe solicitudes de alquiler. Cada solicitud tiene una **hora de inicio**, una **hora de fin** y un **pago**. El estudio solo atiende una solicitud a la vez, pero una puede empezar **exactamente** a la hora en que termina otra.

Implementa una función que calcule la **ganancia máxima** que puede obtener el estudio eligiendo solicitudes que no se crucen.

Debes resolverlo aplicando **programación dinámica**.

## 🧪 Ejemplo de ejecución

Para las solicitudes (ya ordenadas por hora de fin):

| Solicitud | Inicio | Fin | Pago |
|-----------|--------|-----|------|
| 1 | 1 | 3 | 50 |
| 2 | 2 | 5 | 20 |
| 3 | 4 | 6 | 70 |
| 4 | 6 | 7 | 60 |
| 5 | 5 | 8 | 30 |
| 6 | 7 | 9 | 40 |

el programa debería imprimir:

```
S1  anterior compatible: 0  dp = 50
S2  anterior compatible: 0  dp = 50
S3  anterior compatible: 1  dp = 120
S4  anterior compatible: 3  dp = 180
S5  anterior compatible: 2  dp = 180
S6  anterior compatible: 4  dp = 220
Ganancia maxima: 220
```

La mejor selección es S1, S3, S4 y S6 (50 + 70 + 60 + 40).

## 🚧 Restricciones

- La solución debe utilizar programación dinámica ascendente (Bottom-Up), solo con iteraciones.
- Ordena las solicitudes por **hora de fin**.
- Para cada solicitud `i`, busca `p(i)`: la última solicitud anterior que termina **antes o justo cuando** empieza `i` (0 si no hay ninguna).
- `dp[i] = max(dp[i - 1], dp[p(i)] + pago[i])`: o no tomas la solicitud `i`, o la tomas junto con lo mejor que era compatible con ella.
- Complejidad temporal: O(n²) buscando `p(i)` de forma lineal (O(n log n) con búsqueda binaria).
- Complejidad espacial: O(n).
- Debe imprimir el arreglo de soluciones parciales.

> 💡 Es la [suma máxima sin consecutivos](../../01-nivel-basico/03-suma-maxima-sin-consecutivos) generalizada: allí el "anterior compatible" de `i` siempre era `i - 2`; aquí hay que buscarlo.

## 🎯 Reto extra

Exige una **hora de limpieza** entre dos solicitudes y suma un **bono** cuando una empieza exactamente una hora después de la anterior. Ya no basta con conocer `p(i)`: piensa qué estados necesitas para saber si se gana el bono.

⬅️ [Volver al índice](..)
