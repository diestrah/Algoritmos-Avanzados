# 📡 Selección de Antenas para Cobertura de Zonas

🔴 **Dificultad:** Avanzada · 🧠 **Técnica:** Construcción voraz aleatorizada con múltiples inicios
· 📐 **Representación:** Vector de antenas y conjunto de zonas cubiertas

## 📝 Enunciado

Una empresa de telecomunicaciones necesita cubrir todas las zonas de una localidad. Dispone de varias ubicaciones donde puede instalar antenas.

Cada antena tiene un costo de instalación y una lista de zonas que puede cubrir. Una misma zona puede estar cubierta por varias antenas, pero basta con que una antena seleccionada la cubra.

Implementa un procedimiento que construya distintas selecciones mediante una **lista restringida de candidatos (RCL)**, procurando **minimizar el costo total de instalación** sin dejar zonas sin cobertura.

Debes identificar y justificar el criterio de evaluación utilizado. Considera que una antena puede aportar menos zonas nuevas a medida que se seleccionan otras antenas.

En cada paso, selecciona aleatoriamente una antena de la RCL y actualiza las zonas cubiertas. Realiza varias construcciones y conserva la mejor selección encontrada, sin aplicar búsqueda local.

Muestra el orden de selección, las zonas nuevas aportadas por cada antena y el costo total.

## 🧪 Ejemplo de ejecución

Para `8` zonas, identificadas del `1` al `8`, y las siguientes antenas:

| Antena | A | B | C | D | E | F | G | H |
|---|---|---|---|---|---|---|---|---|
| Costo | 8 | 7 | 9 | 6 | 8 | 4 | 5 | 7 |
| Zonas que cubre | 1, 2, 3 | 2, 3, 5 | 3, 4, 5, 6 | 4, 6, 7 | 6, 7, 8 | 1, 5, 8 | 2, 4 | 1, 7, 8 |

Con `α = 1.0` y `1000` iteraciones, una selección factible es:

```text
Zonas por cubrir: 8
Alfa: 1
Iteraciones: 1000

Antenas seleccionadas: [B, D, F]

Aportes de cobertura:
B: [2, 3, 5]
D: [4, 6, 7]
F: [1, 8]

Zonas cubiertas: [1, 2, 3, 4, 5, 6, 7, 8]
Costo total: 17
Cantidad de antenas: 3
```

Las antenas se muestran en el orden en que fueron seleccionadas. Aunque F cubre las zonas `1`, `5` y `8`, solo aporta dos zonas nuevas porque B ya cubrió la zona `5`.

El ejemplo ilustra una selección factible; no demuestra optimalidad ni establece el resultado obligatorio de las iteraciones. El resultado puede variar según el criterio, la semilla y el generador aleatorio utilizados.

Los datos en C++ son:

```cpp
struct Antena {
    char nombre;
    int costo;
    vector<int> zonas;
};

const vector<Antena> antenas{
    {'A', 8, {1, 2, 3}},
    {'B', 7, {2, 3, 5}},
    {'C', 9, {3, 4, 5, 6}},
    {'D', 6, {4, 6, 7}},
    {'E', 8, {6, 7, 8}},
    {'F', 4, {1, 5, 8}},
    {'G', 5, {2, 4}},
    {'H', 7, {1, 7, 8}}
};
```

## 🚧 Restricciones y suposiciones

- La cantidad de zonas es positiva y sus identificadores van de `1` a `cantidadZonas`.
- Las antenas tienen identificadores únicos y costos enteros positivos.
- Cada antena cubre al menos una zona válida y su lista no contiene zonas repetidas.
- Cada antena se selecciona como máximo una vez y su costo se paga una sola vez.
- Una antena seleccionada cubre simultáneamente todas las zonas de su lista.
- Cubrir una zona varias veces no genera beneficios adicionales ni penalizaciones.
- La RCL solo incluye antenas no seleccionadas que aportan al menos una zona todavía no cubierta.
- El aporte de cada candidata y su evaluación se recalculan después de cada selección.
- Cada construcción comienza sin antenas seleccionadas, sin zonas cubiertas y con costo cero.
- Una construcción termina cuando todas las zonas están cubiertas o no quedan candidatas que aporten cobertura.
- Una solución solo es válida si cubre todas las zonas. Si ni siquiera la unión de todas las antenas permite hacerlo, informa que no existe cobertura completa.
- `α` pertenece a `[0, 1]`; las iteraciones son positivas y la semilla se inicializa una sola vez.
- No se permite eliminar antenas ya seleccionadas, fuerza bruta, backtracking, programación dinámica ni búsqueda local.

⬅️ [Volver al índice](..)