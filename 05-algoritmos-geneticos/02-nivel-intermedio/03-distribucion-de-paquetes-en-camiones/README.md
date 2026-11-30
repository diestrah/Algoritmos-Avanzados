# 🚚 Distribución de Paquetes en Camiones

🟡 **Dificultad:** Intermedia · 🧠 **Técnica:** Algoritmo genético · 📐 **Representación:** Bloques binarios de asignación

## 📝 Enunciado

Una empresa dispone de **tres camiones**, cada uno con capacidad máxima `N`, para transportar un conjunto de paquetes.

Debes asignar **todos los paquetes**, cada uno a un único camión, sin superar la capacidad de ninguno.

El objetivo es **minimizar la cantidad de camiones utilizados**. Un camión se considera utilizado si tiene al menos un paquete asignado.

Representa cada individuo mediante un vector binario dividido en bloques de **dos bits por paquete**:

```text
00 → Camion 1
01 → Camion 2
10 → Camion 3
11 → Codigo invalido
```

Desarrolla un algoritmo genético que encuentre una buena distribución. Se permite dejar camiones vacíos, pero no paquetes sin asignar.

## 📊 Datos de prueba

Capacidad por camión: **15**.

| Paquete | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|
| Peso | 4 | 6 | 3 | 5 | 2 | 4 |

Con los parámetros:

```text
Tamaño de población: 6
Generaciones: 100
Tasa de selección: 0.8
Tasa de mutación: 0.1
Punto de corte: 0.5
```

Una posible salida es:

```text
Mejor cromosoma encontrado:
00 | 00 | 00 | 01 | 01 | 01

Camion 1:
Paquetes: 1 2 3
Carga: 13
Capacidad restante: 2

Camion 2:
Paquetes: 4 5 6
Carga: 11
Capacidad restante: 4

Camion 3:
Paquetes: Ninguno
Carga: 0
Capacidad restante: 15

Camiones utilizados: 2
```

Este ejemplo permite comprobar la interpretación del problema; no se exige reproducir exactamente esta distribución.

## ⚙️ Condiciones de implementación

- Genera una población inicial aleatoria, válida y sin clones.
- Considera inválido cualquier cromosoma que contenga el código `11` o exceda la capacidad de algún camión.
- Comprueba los códigos antes de utilizarlos como índices.
- Selecciona padres mediante ruleta con acumulados y con reemplazo.
- Define pesos de selección positivos que favorezcan a los individuos que utilizan menos camiones. Justifica la transformación utilizada.
- Calcula la cantidad de padres mediante `round(cantidadIndividuos × TASA_SELECCION)`.
- Aplica cruce de un punto por bloques completos, generando un hijo por cada pareja ordenada de índices distintos del vector de padres.
- Calcula la cantidad de paquetes heredados del primer padre mediante `round(PUNTO_CORTE × cantidadPaquetes)`. Los restantes se heredan del segundo.
- El corte debe dejar al menos un paquete de cada padre y no puede dividir un bloque de dos bits.
- Independientemente del cruce, genera una versión mutada de cada padre.
- Realiza `round(cantidadGenes × TASA_MUTACION)` intentos de mutación por padre, considerando `cantidadGenes = 2 × cantidadPaquetes`. En cada intento, niega un bit elegido al azar. Las posiciones pueden repetirse.
- La tasa de mutación determina la cantidad de intentos, no una probabilidad de decidir si el padre muta.
- Los operadores deben trabajar sobre copias y conservar los padres originales.
- Descarta los candidatos inválidos después de completar el operador correspondiente, sin repararlos ni generar sustitutos.
- Forma la siguiente generación con los mejores individuos de la población actual y los candidatos válidos, eliminando clones.
- Compara las soluciones por su cantidad de camiones utilizados: una cantidad menor es mejor. En caso de empate, puedes conservar cualquier orden.
- Dos individuos son clones si coinciden en todos sus bits. Las distribuciones que solo intercambian identificadores de camiones se consideran distintas.
- Mantén el tamaño de población y ejecuta todas las generaciones indicadas.
- Al finalizar, muestra únicamente el mejor cromosoma, los paquetes asignados a cada camión, sus cargas, sus capacidades restantes y la cantidad de camiones utilizados.
- No se requiere aplicar inversión.
- No se permite resolver mediante fuerza bruta, backtracking ni programación dinámica.

## 🚧 Suposiciones

- Hay al menos dos paquetes.
- Existen exactamente tres camiones, todos con capacidad `N`.
- Los pesos y la capacidad son enteros positivos.
- Cada paquete pesa como máximo `N` y es indivisible.
- Cada cromosoma contiene exactamente dos bits por paquete.
- El primer bit de cada bloque es el más significativo.
- Los datos admiten una distribución factible.
- Existen suficientes cromosomas válidos distintos para completar la población solicitada.
- Los parámetros de selección producen al menos dos padres.

El algoritmo busca buenas distribuciones, pero **no garantiza encontrar la cantidad mínima de camiones en las generaciones indicadas**.

⬅️ [Volver al nivel intermedio](..)