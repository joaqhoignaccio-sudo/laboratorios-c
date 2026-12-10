# Práctica 04 — Vector Booleano (Bit Packing)

## Descripción
Implementación de un vector de bits en C que almacena **8 bits por byte**, reduciendo el uso de memoria 8× comparado con `char[]`.

## Archivos
| Archivo | Descripción |
|---------|-------------|
| `boolvec.c` | Código fuente principal |

## Compilar y ejecutar
```bash
gcc -Wall -o boolvec boolvec.c
./boolvec
```

## Concepto clave

### Representación en memoria
```
Bits lógicos:  1 0 1 1 0 0 1 0 | 1 1 0 1
               ←─── byte[0] ──→   byte[1]
               bit 0 = MSB del primer byte
```

### Fórmulas de acceso
```c
byte necesario  =  i / 8             // BYTE_IDX(i)
posición en byte = 7 - (i % 8)       // BIT_POS(i)  (MSB = bit 0)
bytes necesarios = (bits - 1) / 8 + 1
```

### Operaciones de bits
```c
// SET bit a 1
data[byte] |=  (1 << pos);

// SET bit a 0
data[byte] &= ~(1 << pos);

// GET bit
bit = (data[byte] >> pos) & 1;
```

## Funciones implementadas
- `bv_create(size)` — crear vector de N bits
- `bv_set(bv, i, val)` — escribir bit i
- `bv_get(bv, i)` — leer bit i
- `bv_and(a, b)` — AND lógico bit a bit
- `bv_or(a, b)` — OR lógico bit a bit
- `bv_not(a)` — NOT lógico
- `bv_print(bv, label)` — mostrar bits
- `bv_free(bv)` — liberar memoria
