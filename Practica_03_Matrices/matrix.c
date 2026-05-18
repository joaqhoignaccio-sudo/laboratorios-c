#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ─── Matriz dinámica 2D ─────────────────────────────────────────────────── */

/* Crear matriz de n filas × m columnas */
int **matrix_create(int n, int m) {
    int **mat = (int **)malloc(n * sizeof(int *));
    if (!mat) { fprintf(stderr, "Error: malloc filas\n"); exit(1); }
    for (int i = 0; i < n; i++) {
        mat[i] = (int *)calloc(m, sizeof(int));
        if (!mat[i]) { fprintf(stderr, "Error: calloc fila %d\n", i); exit(1); }
    }
    return mat;
}

/* Liberar matriz */
void matrix_free(int **mat, int n) {
    for (int i = 0; i < n; i++) free(mat[i]);
    free(mat);
}

/* Imprimir matriz */
void matrix_print(int **mat, int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            printf("%4d", mat[i][j]);
        printf("\n");
    }
}

/* ─── Formato CSR (Compressed Sparse Row) ───────────────────────────────── */
/*
 * CSR almacena solo los elementos no nulos de una matriz dispersa.
 * Tres arreglos:
 *   values[]    — valores no nulos
 *   col_idx[]   — columna de cada valor
 *   row_ptr[]   — posición inicial de cada fila en values[]
 */

typedef struct {
    int  *values;   /* valores no nulos                  */
    int  *col_idx;  /* columna de cada valor             */
    int  *row_ptr;  /* índice de inicio de cada fila     */
    int   nnz;      /* número de elementos no nulos      */
    int   rows;
    int   cols;
} CSR;

/* Convertir matriz densa a CSR */
CSR csr_from_dense(int **mat, int n, int m) {
    CSR csr;
    csr.rows = n;
    csr.cols = m;
    csr.nnz  = 0;

    /* Contar no nulos */
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (mat[i][j] != 0) csr.nnz++;

    csr.values  = (int *)malloc(csr.nnz * sizeof(int));
    csr.col_idx = (int *)malloc(csr.nnz * sizeof(int));
    csr.row_ptr = (int *)malloc((n + 1) * sizeof(int));

    int k = 0;
    for (int i = 0; i < n; i++) {
        csr.row_ptr[i] = k;
        for (int j = 0; j < m; j++) {
            if (mat[i][j] != 0) {
                csr.values[k]  = mat[i][j];
                csr.col_idx[k] = j;
                k++;
            }
        }
    }
    csr.row_ptr[n] = csr.nnz;
    return csr;
}

/* Imprimir estructura CSR */
void csr_print(CSR *csr) {
    printf("CSR — %d filas, %d cols, %d no-nulos\n",
           csr->rows, csr->cols, csr->nnz);

    printf("values:  ");
    for (int i = 0; i < csr->nnz; i++) printf("%d ", csr->values[i]);

    printf("\ncol_idx: ");
    for (int i = 0; i < csr->nnz; i++) printf("%d ", csr->col_idx[i]);

    printf("\nrow_ptr: ");
    for (int i = 0; i <= csr->rows; i++) printf("%d ", csr->row_ptr[i]);
    printf("\n");
}

/* Multiplicar CSR × vector */
void csr_matvec(CSR *csr, int *x, int *y) {
    for (int i = 0; i < csr->rows; i++) {
        y[i] = 0;
        for (int k = csr->row_ptr[i]; k < csr->row_ptr[i + 1]; k++)
            y[i] += csr->values[k] * x[csr->col_idx[k]];
    }
}

/* Liberar CSR */
void csr_free(CSR *csr) {
    free(csr->values);
    free(csr->col_idx);
    free(csr->row_ptr);
}

/* ─── Main ──────────────────────────────────────────────────────────────── */
int main(void) {
    int n = 4, m = 4;

    int **mat = matrix_create(n, m);

    /* Llenar con algunos valores (matriz dispersa de ejemplo) */
    mat[0][0] = 5;
    mat[0][3] = 3;
    mat[1][1] = 8;
    mat[2][2] = 6;
    mat[3][0] = 2;
    mat[3][3] = 7;

    printf("=== Matriz densa (%dx%d) ===\n", n, m);
    matrix_print(mat, n, m);

    printf("\n=== Representación CSR ===\n");
    CSR csr = csr_from_dense(mat, n, m);
    csr_print(&csr);

    /* Multiplicación CSR × vector */
    int x[4] = {1, 1, 1, 1};
    int y[4] = {0};
    csr_matvec(&csr, x, y);
    printf("\nCSR × [1,1,1,1] = [%d, %d, %d, %d]\n", y[0], y[1], y[2], y[3]);

    csr_free(&csr);
    matrix_free(mat, n);
    return 0;
}
