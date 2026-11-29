# 🔀 Cruce, Mutación e Inversión de Cadenas Binarias

🟢 **Dificultad:** Básica · 🧠 **Técnica:** Operadores genéticos · 📐 **Representación:** Vectores binarios

## 📝 Enunciado

Dados dos cromosomas binarios de igual longitud, implementa los siguientes operadores:

- **Cruce de un punto:** genera un hijo con el segmento inicial del padre y el segmento final de la madre. El corte se determina mediante una proporción de la longitud del cromosoma.
- **Cruce uniforme:** genera un hijo eligiendo aleatoriamente, para cada posición, si hereda el gen del padre o de la madre.
- **Mutación:** recorre un cromosoma y niega cada bit con una probabilidad determinada.
- **Inversión:** siguiendo la definición utilizada en el curso, niega todos los bits del cromosoma: cambia cada `0` por `1` y cada `1` por `0`.

Aplica cada tipo de cruce por separado sobre los **mismos padres**. Después, aplica la mutación al hijo obtenido en cada caso.

Para demostrar la inversión, genera otro hijo mediante cruce de un punto y aplica la inversión sin mutarlo previamente.

El programa debe mostrar:

- Los padres utilizados.
- El punto de corte del cruce de un punto.
- El hijo de cada cruce antes y después de mutar.
- El cromosoma antes y después de aplicar la inversión.

**Nota:** Esta es una **práctica aislada de operadores**. No se requiere validar aberraciones; esa validación se integrará en el ejercicio 4.

## 🧪 Ejemplo de ejecución

Para los siguientes padres:

```text
Padre: 1 1 0 0 1 0
Madre: 0 0 1 1 0 1
```

Con `PUNTO_CORTE = 0.5` y `PROB_MUTAR = 0.1`, una posible salida es:

```text
Cruce de un punto:
Punto de corte: 3

Antes de mutar:
1 1 0 1 0 1

Despues de mutar:
1 1 0 0 0 1

Cruce uniforme:

Antes de mutar:
1 0 0 1 1 1

Despues de mutar:
1 0 0 1 1 1

Ejemplo de inversion:
Punto de corte: 3

Antes de invertir:
1 1 0 1 0 1

Despues de invertir:
0 0 1 0 1 0
```

Los resultados de la mutación y del cruce uniforme pueden variar según la semilla y las elecciones aleatorias.

El cruce de un punto produce el mismo hijo mientras se mantengan los padres y la proporción de corte.

## 🚧 Restricciones y suposiciones

- Los padres tienen la misma longitud y contienen únicamente valores `0` o `1`.
- La cantidad de genes es mayor o igual que dos.
- Puedes definir los padres directamente en el programa.
- Los operadores aplicados a los hijos no deben modificar los padres originales.
- Cada llamada a una función de cruce devuelve exactamente un hijo con la misma longitud que sus padres.
- Siempre se aplica el cruce: no se utiliza una probabilidad para decidir si ocurre.
- El hijo puede coincidir con alguno de los padres.
- Se permiten cromosomas formados únicamente por ceros en esta práctica.

### 🔀 Cruce de un punto

Calcula el punto de corte mediante:

```text
puntoDeCorte = (int)round(PUNTO_CORTE × cantidadGenes)
```

La conversión a entero trunca la parte decimal.

- `PUNTO_CORTE` representa una proporción de la longitud, no una probabilidad de cruce.
- Elige una proporción que produzca un corte entre `1` y `cantidadGenes - 1`, inclusive.
- El hijo recibe las posiciones anteriores al corte del padre y las posiciones desde el corte de la madre.
- Con seis genes y `PUNTO_CORTE = 0.5`, recibe tres genes de cada padre.
- Con una cantidad impar de genes, los segmentos pueden tener longitudes diferentes.

### 🧩 Cruce uniforme

- Para cada posición, elige con probabilidad `0.5` si el hijo recibe el gen del padre o de la madre.
- Realiza una decisión nueva para cada posición.
- No se exige heredar exactamente la mitad de los genes de cada padre.

### 🧬 Mutación

- `PROB_MUTAR` pertenece al intervalo `[0, 1]`.
- Realiza una única decisión de mutación por hijo.
- Si ocurre la mutación, elige aleatoriamente una posición y niega ese bit: cambia `0` por `1` o `1` por `0`.
- Cada hijo cambia como máximo un bit.
- Con probabilidad `0`, ningún bit cambia.
- Con probabilidad `1`, cambia exactamente un bit.
- Si utilizas sorteos con `rand() % 100`, trabaja con probabilidades en pasos de `0.01`.
### 🔄 Inversión

- Recorre el cromosoma y niega todos sus bits.
- No cambies el orden de las posiciones.
- Aplica siempre el operador en la demostración; no necesitas una probabilidad de inversión.
- La inversión conserva la longitud y la representación binaria.

En esta práctica, la diferencia entre mutación e inversión es que la mutación decide aleatoriamente (o se especifican) 
qué bits modifica, mientras que la inversión modifica todos.

### 🛠️ Organización

- Implementa funciones separadas para el cruce de un punto, el cruce uniforme, la mutación y la inversión.
- Reutiliza la función de impresión de individuos.
- Inicializa la semilla aleatoria una sola vez al comenzar el programa.
- En este ejercicio no se aplican selección de padres, evaluación de fitness, validación de aberraciones, eliminación 
- de clones ni reemplazo generacional.

Los operadores generan nuevas combinaciones, pero **no garantizan mejorar la calidad de una solución**.

⬅️ [Volver al nivel básico](..)