# 🔴 Nivel avanzado

Este nivel combina los **algoritmos genéticos** con restricciones de tiempo, presupuestos, conflictos y múltiples rutas. También incorpora la construcción GRASP para generar poblaciones iniciales.

## 🎯 Objetivos

Al finalizar este nivel deberías poder:

- evaluar soluciones mediante simulaciones de horarios y recorridos
- distinguir restricciones obligatorias de penalizaciones
- combinar GRASP con algoritmos genéticos
- trabajar con objetivos ordenados por prioridad
- representar varias rutas dentro de un individuo
- adaptar los operadores y la detección de aberraciones a restricciones combinadas

## 📚 Ejercicios

| # | Ejercicio | Habilidad nueva | Relacionado con |
|---|-----------|-----------------|-----------------|
| 2 | [💼 Asignación de tareas a agentes con presupuesto](02-asignacion-de-tareas-con-grasp) | Generar la población inicial con GRASP | Examen 2: 2025-1 (P2, P3) |

🚧 **Próximamente:**

| # | Ejercicio | Relacionado con |
|---|-----------|-----------------|
| 1 | Programación de tareas con ventanas de tiempo | Examen 2: 2024-2 (P2) |
| 3 | Planificación de exámenes por franjas horarias | Examen 2: 2025-1 (P1) |
| 4 | Corte de barras con prioridades de desperdicio | Examen 2: 2025-1 (P3) |
| 5 | Rutas de reparto con múltiples vehículos | Lab 5: 2025-1 (P1); Examen 2: 2025-2 (P2) |

## 👀 Antes de comenzar

Identifica qué representa el cromosoma y cómo se transforma en una solución completa. La evaluación puede requerir construir horarios, acumular recursos o separar rutas.

Cuando existan varios objetivos, define su prioridad. Por ejemplo, minimizar primero la cantidad de barras incompletas y después el desperdicio requiere comparar ambos criterios en ese orden.

Si utilizas GRASP para inicializar la población, genera distintas construcciones válidas. Repetir una misma solución no aporta diversidad.

## 🧪 Interpretación de resultados

Compara configuraciones mediante varias ejecuciones y conserva condiciones equivalentes: datos, generaciones y tamaño de población.

Encontrar una solución de buena calidad no demuestra que sea óptima. Asimismo, no encontrar una solución factible no demuestra que el problema sea imposible.

⬅️ [Volver a algoritmos evolutivos](..)