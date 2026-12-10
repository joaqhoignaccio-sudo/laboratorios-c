# Práctica 03 — Matrices Dinámicas y Formato CSR

## Descripción
Implementación de matrices 2D con memoria dinámica en C y representación eficiente de **matrices dispersas** usando el formato **CSR (Compressed Sparse Row)**.

## Archivos
| Archivo | Descripción |
|---------|-------------|
| `matrix.c` | Código fuente principal |

## Compilar y ejecutar
```bash
gcc -Wall -o matrix matrix.c
./matrix
```

## Conceptos clave

### Matriz dinámica
```c
int **mat = malloc(n * sizeof(int *));   // array de punteros (filas)
mat[i]    = calloc(m, sizeof(int));      // cada fila es un array
```
Liberar en orden inverso: primero cada fila, luego el array de punteros.

### Formato CSR
Guarda solo los elementos **no nulos** en tres arreglos:

| Arreglo | Contenido |
|---------|-----------|
| `values[]` | Valores no nulos |
| `col_idx[]` | Columna de cada valor |
| `row_ptr[]` | Índice de inicio de cada fila |

**Ejemplo** — Matriz 4×4 con 6 elementos no nulos:
```
Densa:          CSR:
5 0 0 3         values:  [5, 3, 8, 6, 2, 7]
0 8 0 0   →    col_idx: [0, 3, 1, 2, 0, 3]
0 0 6 0         row_ptr: [0, 2, 3, 4, 6]
2 0 0 7
```

## Funciones implementadas
- `matrix_create(n, m)` — crear matriz dinámica
- `matrix_free(mat, n)` — liberar memoria
- `matrix_print(mat, n, m)` — imprimir matriz
- `csr_from_dense(mat, n, m)` — convertir a CSR
- `csr_matvec(csr, x, y)` — multiplicar CSR por vector
- `csr_print(csr)` — mostrar estructura CSR
