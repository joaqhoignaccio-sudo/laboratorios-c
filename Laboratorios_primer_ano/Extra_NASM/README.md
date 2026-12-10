# Extra — Programas en NASM x86 Assembly

## Descripción
Programas escritos en **NASM (Netwide Assembler)** para arquitectura x86 de 32 bits. Ensamblador de bajo nivel donde se trabaja directamente con registros de la CPU.

## Archivos
| Archivo | Descripción |
|---------|-------------|
| `reverse_digits.asm` | Inversión de dígitos: N=123 → V=321 |
| `bubble_sort.asm` | Burbuja + condición de igualdad ×2 |

## Compilar (Linux 32-bit)

```bash
# reverse_digits
nasm -f elf32 reverse_digits.asm -o reverse_digits.o
gcc -m32 reverse_digits.o -o reverse_digits
./reverse_digits

# bubble_sort
nasm -f elf32 bubble_sort.asm -o bubble_sort.o
gcc -m32 bubble_sort.o -o bubble_sort
./bubble_sort
```

## Registros principales usados

| Registro | Uso en estos programas |
|----------|----------------------|
| `eax` | Valor principal / cociente en `div` |
| `ebx` | Resultado acumulado |
| `ecx` | Divisor / contador |
| `edx` | Residuo en `div` |
| `esi` | Índice exterior (i) |
| `edi` | Índice interior (j) |

## Instrucciones clave

```nasm
div  ecx       ; eax = eax/ecx,  edx = eax%ecx
imul eax, 10   ; eax = eax * 10
cmp  eax, ebx  ; comparar sin modificar registros
jne  .label    ; saltar si No Igual
jle  .label    ; saltar si Menor o Igual
test eax, eax  ; AND lógico (para verificar si eax == 0)
```

## reverse_digits — Paso a paso (N = 123)

| Iteración | `eax` | `edx` (dígito) | `ebx` (V) |
|-----------|-------|----------------|-----------|
| 1 | 12 | 3 | 0×10+3 = **3** |
| 2 | 1  | 2 | 3×10+2 = **32** |
| 3 | 0  | 1 | 32×10+1 = **321** |
