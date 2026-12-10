#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Vector booleano — almacena bits empaquetados en bytes.
 * 8 bits por byte: reduce uso de memoria 8× comparado con char[].
 *
 * Fórmula clave:
 *   byte necesario para el bit i  →  i / 8
 *   posición dentro del byte      →  7 - (i % 8)   (MSB = bit 0)
 */

#define BYTE_IDX(i)  ((i) / 8)
#define BIT_POS(i)   (7 - ((i) % 8))
#define BYTES_NEEDED(bits) (((bits) - 1) / 8 + 1)

typedef struct {
    unsigned char *data;  /* arreglo de bytes              */
    int            size;  /* número de bits lógicos        */
    int            bytes; /* número de bytes reservados    */
} BoolVector;

/* Crear vector de `size` bits (todos en 0) */
BoolVector bv_create(int size) {
    BoolVector bv;
    bv.size  = size;
    bv.bytes = BYTES_NEEDED(size);
    bv.data  = (unsigned char *)calloc(bv.bytes, 1);
    if (!bv.data) { fprintf(stderr, "Error: calloc\n"); exit(1); }
    return bv;
}

/* Liberar */
void bv_free(BoolVector *bv) {
    free(bv->data);
    bv->data = NULL;
}

/* Escribir bit i */
void bv_set(BoolVector *bv, int i, int val) {
    if (i < 0 || i >= bv->size) return;
    if (val)
        bv->data[BYTE_IDX(i)] |=  (1 << BIT_POS(i));
    else
        bv->data[BYTE_IDX(i)] &= ~(1 << BIT_POS(i));
}

/* Leer bit i */
int bv_get(const BoolVector *bv, int i) {
    if (i < 0 || i >= bv->size) return -1;
    return (bv->data[BYTE_IDX(i)] >> BIT_POS(i)) & 1;
}

/* Operaciones lógicas AND, OR, NOT */
BoolVector bv_and(const BoolVector *a, const BoolVector *b) {
    BoolVector res = bv_create(a->size);
    for (int i = 0; i < a->bytes; i++)
        res.data[i] = a->data[i] & b->data[i];
    return res;
}

BoolVector bv_or(const BoolVector *a, const BoolVector *b) {
    BoolVector res = bv_create(a->size);
    for (int i = 0; i < a->bytes; i++)
        res.data[i] = a->data[i] | b->data[i];
    return res;
}

BoolVector bv_not(const BoolVector *a) {
    BoolVector res = bv_create(a->size);
    for (int i = 0; i < a->bytes; i++)
        res.data[i] = ~a->data[i];
    return res;
}

/* Imprimir bits */
void bv_print(const BoolVector *bv, const char *label) {
    printf("%-8s [%d bits, %d bytes]: ", label, bv->size, bv->bytes);
    for (int i = 0; i < bv->size; i++)
        printf("%d", bv_get(bv, i));
    printf("\n");
}

/* Imprimir bytes en binario (representación interna) */
void bv_print_raw(const BoolVector *bv) {
    printf("Bytes internos: ");
    for (int b = 0; b < bv->bytes; b++) {
        for (int bit = 7; bit >= 0; bit--)
            printf("%d", (bv->data[b] >> bit) & 1);
        printf(" ");
    }
    printf("\n");
}

/* ─── Main ──────────────────────────────────────────────────────────────── */
int main(void) {
    printf("=== Vector Booleano ===\n\n");

    /* Crear dos vectores de 12 bits */
    BoolVector a = bv_create(12);
    BoolVector b = bv_create(12);

    /* Llenar a = 101101001100 */
    int bits_a[] = {1,0,1,1,0,1,0,0,1,1,0,0};
    /* Llenar b = 110010110101 */
    int bits_b[] = {1,1,0,0,1,0,1,1,0,1,0,1};

    for (int i = 0; i < 12; i++) {
        bv_set(&a, i, bits_a[i]);
        bv_set(&b, i, bits_b[i]);
    }

    bv_print(&a, "A");
    bv_print(&b, "B");
    printf("\n");

    /* Representación interna */
    printf("A — ");
    bv_print_raw(&a);

    printf("\n=== Operaciones lógicas ===\n");
    BoolVector res_and = bv_and(&a, &b);
    BoolVector res_or  = bv_or(&a, &b);
    BoolVector res_not = bv_not(&a);

    bv_print(&res_and, "A AND B");
    bv_print(&res_or,  "A OR B");
    bv_print(&res_not, "NOT A");

    printf("\n=== Eficiencia de memoria ===\n");
    printf("12 bits en char[]: %lu bytes\n", 12 * sizeof(char));
    printf("12 bits en BoolVector: %d bytes\n", a.bytes);

    bv_free(&a);
    bv_free(&b);
    bv_free(&res_and);
    bv_free(&res_or);
    bv_free(&res_not);
    return 0;
}
