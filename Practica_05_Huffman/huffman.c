#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS   256
#define MAX_CODE    64

/* ─── Estructuras ────────────────────────────────────────────────────────── */

typedef struct Node {
    unsigned char  ch;
    int            freq;
    struct Node   *izq;
    struct Node   *der;
} Node;

/* Min-Heap (cola de prioridad mínima) */
typedef struct {
    Node **data;
    int    size;
    int    cap;
} MinHeap;

/* Tabla de códigos Huffman */
typedef struct {
    char code[MAX_CODE];
} HuffCode;

/* ─── Min-Heap ───────────────────────────────────────────────────────────── */

MinHeap *heap_create(int cap) {
    MinHeap *h = malloc(sizeof(MinHeap));
    h->data = malloc(cap * sizeof(Node *));
    h->size = 0;
    h->cap  = cap;
    return h;
}

void heap_swap(MinHeap *h, int i, int j) {
    Node *tmp = h->data[i];
    h->data[i] = h->data[j];
    h->data[j] = tmp;
}

/* Subir el nodo en posición i hasta su lugar correcto */
void heapify_arriba(MinHeap *h, int i) {
    while (i > 0) {
        int padre = (i - 1) / 2;
        if (h->data[padre]->freq > h->data[i]->freq) {
            heap_swap(h, padre, i);
            i = padre;
        } else break;
    }
}

/* Bajar el nodo en posición i hasta su lugar correcto */
void heapify_abajo(MinHeap *h, int i) {
    while (1) {
        int min = i, l = 2*i+1, r = 2*i+2;
        if (l < h->size && h->data[l]->freq < h->data[min]->freq) min = l;
        if (r < h->size && h->data[r]->freq < h->data[min]->freq) min = r;
        if (min == i) break;
        heap_swap(h, i, min);
        i = min;
    }
}

void heap_push(MinHeap *h, Node *n) {
    h->data[h->size++] = n;
    heapify_arriba(h, h->size - 1);
}

Node *heap_pop(MinHeap *h) {
    Node *top = h->data[0];
    h->data[0] = h->data[--h->size];
    heapify_abajo(h, 0);
    return top;
}

/* ─── Árbol de Huffman ───────────────────────────────────────────────────── */

Node *node_new(unsigned char ch, int freq, Node *izq, Node *der) {
    Node *n = malloc(sizeof(Node));
    n->ch   = ch;
    n->freq = freq;
    n->izq  = izq;
    n->der  = der;
    return n;
}

/* Construir árbol desde frecuencias */
Node *huffman_build(int freq[MAX_CHARS]) {
    MinHeap *h = heap_create(MAX_CHARS);

    for (int i = 0; i < MAX_CHARS; i++)
        if (freq[i] > 0)
            heap_push(h, node_new((unsigned char)i, freq[i], NULL, NULL));

    while (h->size > 1) {
        Node *a = heap_pop(h);
        Node *b = heap_pop(h);
        heap_push(h, node_new(0, a->freq + b->freq, a, b));
    }

    Node *raiz = heap_pop(h);
    free(h->data);
    free(h);
    return raiz;
}

/* ─── Generar tabla de códigos ───────────────────────────────────────────── */

void generar_codigos(Node *raiz, char *buf, int prof,
                     HuffCode tabla[MAX_CHARS]) {
    if (!raiz) return;

    /* Hoja → guardar código */
    if (!raiz->izq && !raiz->der) {
        buf[prof] = '\0';
        strcpy(tabla[raiz->ch].code, buf);
        return;
    }

    buf[prof] = '0';
    generar_codigos(raiz->izq, buf, prof + 1, tabla);

    buf[prof] = '1';
    generar_codigos(raiz->der, buf, prof + 1, tabla);
}

/* ─── Liberar árbol ──────────────────────────────────────────────────────── */

void huffman_free(Node *n) {
    if (!n) return;
    huffman_free(n->izq);
    huffman_free(n->der);
    free(n);
}

/* ─── Main ───────────────────────────────────────────────────────────────── */

int main(void) {
    const char *texto = "este es un ejemplo de compresion huffman";
    int len = (int)strlen(texto);

    printf("=== Algoritmo de Huffman ===\n");
    printf("Texto: \"%s\"\n", texto);
    printf("Longitud: %d caracteres\n\n", len);

    /* 1. Calcular frecuencias */
    int freq[MAX_CHARS] = {0};
    for (int i = 0; i < len; i++)
        freq[(unsigned char)texto[i]]++;

    printf("=== Frecuencias ===\n");
    for (int i = 0; i < MAX_CHARS; i++)
        if (freq[i] > 0)
            printf("  '%c' : %d\n", (char)i, freq[i]);

    /* 2. Construir árbol */
    Node *raiz = huffman_build(freq);

    /* 3. Generar tabla de códigos */
    HuffCode tabla[MAX_CHARS];
    memset(tabla, 0, sizeof(tabla));
    char buf[MAX_CODE];
    generar_codigos(raiz, buf, 0, tabla);

    printf("\n=== Tabla de códigos Huffman ===\n");
    for (int i = 0; i < MAX_CHARS; i++)
        if (freq[i] > 0)
            printf("  '%c' : %s\n", (char)i, tabla[i].code);

    /* 4. Calcular bits necesarios */
    int bits_huffman = 0;
    for (int i = 0; i < len; i++)
        bits_huffman += (int)strlen(tabla[(unsigned char)texto[i]].code);

    printf("\n=== Comparación de tamaño ===\n");
    printf("Sin comprimir : %d bits (%d bytes)\n", len * 8, len);
    printf("Con Huffman   : %d bits (~%d bytes)\n",
           bits_huffman, (bits_huffman + 7) / 8);
    printf("Ratio         : %.1f%%\n",
           100.0f * bits_huffman / (len * 8));

    huffman_free(raiz);
    return 0;
}
