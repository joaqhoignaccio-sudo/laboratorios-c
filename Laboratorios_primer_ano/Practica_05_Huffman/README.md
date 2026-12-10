# Práctica 05 — Algoritmo de Huffman (Compresión de texto)

## Descripción
Implementación del algoritmo de **compresión Huffman** en C usando un **Min-Heap** (árbol binario de mínimos). Los caracteres más frecuentes reciben códigos más cortos, reduciendo el espacio total.

## Archivos
| Archivo | Descripción |
|---------|-------------|
| `huffman.c` | Código fuente principal |

## Compilar y ejecutar
```bash
gcc -Wall -o huffman huffman.c
./huffman
```

## Flujo del algoritmo
```
Texto → Frecuencias → Min-Heap → Árbol Huffman → Tabla de códigos → Bits comprimidos
```

### Paso a paso
1. Contar frecuencia de cada carácter
2. Insertar cada carácter como hoja en el Min-Heap
3. Extraer los 2 nodos de menor frecuencia → combinar en nodo padre
4. Repetir hasta quedar con 1 nodo (la raíz)
5. Recorrer el árbol: izquierda = `0`, derecha = `1`

### Ejemplo
```
Texto: "este es un ejemplo"

Árbol (simplificado):
         [raíz]
        /       \
     [e:6]    [resto]
               /    \
           [s:2]   [ ... ]

Código de 'e' → 0  (más corto, más frecuente)
Código de 'z' → 110110 (más largo, menos frecuente)
```

## Estructuras implementadas
- `Node` — nodo del árbol (carácter + frecuencia + hijos)
- `MinHeap` — cola de prioridad mínima
- `HuffCode[256]` — tabla de códigos por carácter

## Funciones clave
| Función | Descripción |
|---------|-------------|
| `huffman_build(freq)` | Construye el árbol desde frecuencias |
| `generar_codigos(raiz, buf, prof, tabla)` | Recorre el árbol y guarda los códigos |
| `heapify_abajo(h, i)` | Mantiene el orden del heap tras extraer |
| `heap_push / heap_pop` | Insertar y extraer del min-heap |
| `huffman_free(n)` | Liberar memoria del árbol recursivamente |
