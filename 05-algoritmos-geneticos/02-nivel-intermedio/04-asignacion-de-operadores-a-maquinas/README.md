# 🏭 Asignación de Operadores a Máquinas

🟡 **Dificultad:** Intermedia · 🧠 **Técnica:** Algoritmo genético · 📐 **Representación:** Vector de asignaciones enteras

## 📝 Enunciado

Una empresa dispone de varios operadores y máquinas. La ganancia que produce cada operador depende de la máquina en la que trabaja.

Debes encontrar una asignación que **maximice la ganancia total**, cumpliendo que:

- Cada operador trabaje como máximo en una máquina.
- Cada máquina tenga al menos un operador.
- Ninguna máquina supere su cantidad máxima de operadores.

Se permite dejar operadores sin asignar. Estos no generan ganancias.

Representa cada individuo mediante un vector de enteros. La posición identifica al operador y el valor indica su asignación:

- `0`: operador sin asignar.
- `1` a `cantidadMaquinas`: identificador de la máquina asignada.

Una máquina puede aparecer varias veces en el cromosoma: **no es una permutación**.

Desarrolla un algoritmo genético que encuentre una buena asignación.

## 📊 Datos de prueba

La ganancia de asignar cada operador a cada máquina es:

| Operador / Máquina | 1 | 2 | 3 |
|---|---:|---:|---:|
| 1 | 9 | 4 | 6 |
| 2 | 5 | 8 | 3 |
| 3 | 7 | 6 | 9 |
| 4 | 8 | 5 | 4 |
| 5 | 3 | 7 | 8 |

Las capacidades son:

| Máquina | 1 | 2 | 3 |
|---|---|---|---|
| Máximo de operadores | 2 | 2 | 2 |

Con los parámetros:

```text
Tamaño de población: 6
Generaciones: 100
Tasa de selección: 0.8
Tasa de mutación: 0.1
```

Una posible salida es:

```text
Mejor cromosoma encontrado: 0 1 2 0 2

Asignaciones:
Operador 1 -> Maquina 1 | Ganancia: 9
Operador 2 -> Maquina 2 | Ganancia: 8
Operador 3 -> Maquina 3 | Ganancia: 9
Operador 4 -> Maquina 1 | Ganancia: 8
Operador 5 -> Maquina 3 | Ganancia: 8

Ocupacion por maquina:
Maquina 1: 2 de 2 operadores
Maquina 2: 1 de 2 operadores
Maquina 3: 2 de 2 operadores

Ganancia total: 42
```
Si un operador tiene el gen `0`, debe mostrarse como `Sin asignar`, con ganancia cero.

Este ejemplo permite comprobar la interpretación del problema; no se exige reproducir exactamente esta asignación.

## ⚙️ Condiciones de implementación

- Genera una población inicial aleatoria, válida y sin clones.
- Aplica cruce uniforme, generando un hijo por cada pareja ordenada de índices distintos del vector de padres. Cada gen se hereda de cualquiera de los dos padres con probabilidad `0.5`.
- Independientemente del cruce, genera una versión mutada de cada padre.
- Las posiciones pueden repetirse entre intentos. La tasa determina la cantidad de intentos, no una probabilidad de decidir si el padre muta.
- No utilices la negación `!` para mutar: los genes representan índices de máquinas, no bits.
- Al finalizar, muestra únicamente el mejor cromosoma, la asignación de cada operador, la ocupación de las máquinas y la ganancia total.
- No se permite resolver mediante fuerza bruta, backtracking ni programación dinámica.

## 🚧 Suposiciones

- Hay al menos dos máquinas.
- La cantidad de operadores es mayor o igual que la cantidad de máquinas.
- La matriz de ganancias tiene una fila por operador y una columna por máquina.
- Las ganancias y las capacidades son enteros positivos.
- Cada cromosoma contiene exactamente un gen por operador.
- Los valores permitidos van de `0` a `cantidadMaquinas`.
- Existen suficientes asignaciones válidas distintas para completar la población.
- El tamaño de población es mayor o igual que dos.
- Los parámetros de selección producen al menos dos padres.

El algoritmo busca buenas asignaciones, pero **no garantiza encontrar la de mayor ganancia posible**.

⬅️ [Volver al nivel intermedio](..)