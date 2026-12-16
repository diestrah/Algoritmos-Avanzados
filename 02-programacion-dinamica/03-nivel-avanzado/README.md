# 🔴 Nivel avanzado

Este nivel se enfoca en **diseñar el estado**: ya no basta con una posición o una capacidad, sino que hay que decidir qué más recordar (el último color, la última transacción, la máquina actual) y, a veces, ordenar los datos antes de llenar la tabla.

## 🎯 Objetivos

Al finalizar este nivel deberías poder:

- agregar una dimensión al estado cuando una posición no alcanza
- ordenar los datos para que la tabla se pueda llenar en una sola pasada
- reconocer un problema conocido (LIS, suma sin consecutivos) dentro de un enunciado nuevo
- marcar estados imposibles y detectar cuando no hay solución

## 📚 Ejercicios

| # | Ejercicio | Habilidad nueva | Complejidad | Relacionado con |
|---|-----------|-----------------|-------------|-----------------|
| 1 | [🎨 Franjas de colores](01-franjas-de-colores) | Estado con el último color usado | O(n · c²) | Lab 2: 2025-2 (P1) |
| 2 | [📦 Apilar cajas](02-apilar-cajas) | Generar rotaciones y ordenar antes de la tabla | O(n²) | Examen 1: 2025-1 (P2) |
| 3 | [🎤 Selección de eventos con pago](03-seleccion-de-eventos-con-pago) | Buscar el anterior compatible | O(n²) | Lab 2: 2026-1 (P1) |
| 4 | [💱 Compra y venta con k transacciones](04-compra-y-venta-con-k-transacciones) | Transición que recorre todo el pasado | O(k · n²) | Examen 1: 2024-2 (P1) |
| 5 | [🏭 Procesos en máquinas consecutivas](05-procesos-en-maquinas-consecutivas) | Partir una secuencia en bloques con estados imposibles | O(n · m) | Examen 1: 2026-2 (P2) |

⬅️ [Volver al índice](..)
