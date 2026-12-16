# 🪙 Cambio de monedas

La misma pregunta, **tres variantes**. Lo que cambia entre ellas es si cada moneda se puede usar **muchas veces** o **solo una vez**, y qué se guarda en la tabla: formas, mínimos o un sí/no.

## 📚 Ejercicios

| # | Ejercicio | Habilidad nueva | Complejidad | Dificultad |
|---|-----------|-----------------|-------------|------------|
| 1 | [🔢 Contar formas de dar el cambio](01-contar-formas) | Monedas ilimitadas: recorrer el monto de menor a mayor | O(n · monto) | 🟡 Intermedia |
| 2 | [📉 Mínimo de monedas](02-minimo-de-monedas) | Minimizar en lugar de contar, y marcar montos imposibles | O(n · monto) | 🟡 Intermedia |
| 3 | [🧾 Montos alcanzables](03-montos-alcanzables) | Monedas limitadas: recorrer el monto de mayor a menor | O(n · suma) | 🟡 Intermedia |

> 💡 Compara el ejercicio 1 con el 3: el código es casi igual, pero el **sentido del bucle** decide si una moneda se puede reutilizar.

⬅️ [Volver al índice](..)
