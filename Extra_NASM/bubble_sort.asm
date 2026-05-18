; ─────────────────────────────────────────────────────────────────
; bubble_sort.asm — Arreglo de 3 enteros: a, b, c
;   Si a == b == c  →  multiplicar todos por 2
;   Luego ordenar ascendentemente (Burbuja)
;
; Compilar:
;   nasm -f elf32 bubble_sort.asm -o bubble_sort.o
;   gcc -m32 bubble_sort.o -o bubble_sort
;   ./bubble_sort
; ─────────────────────────────────────────────────────────────────

section .data
    arr  dd  5, 3, 8           ; arreglo de ejemplo (a, b, c)
    n    dd  3                 ; tamaño del arreglo
    fmt1 db  "Original: %d %d %d", 10, 0
    fmt2 db  "Iguales, x2: %d %d %d", 10, 0
    fmt3 db  "Ordenado: %d %d %d", 10, 0

section .text
    global main
    extern printf

; ─────────────────────────────────────────────────────────────────
main:
    ; Imprimir valores originales
    push dword [arr+8]
    push dword [arr+4]
    push dword [arr]
    push fmt1
    call printf
    add  esp, 16

    ; ── Verificar si a == b == c ──────────────────────────────
    mov  eax, [arr]
    mov  ebx, [arr+4]
    mov  ecx, [arr+8]

    cmp  eax, ebx
    jne  .no_iguales
    cmp  ebx, ecx
    jne  .no_iguales

    ; Son iguales → multiplicar por 2
    imul eax, 2
    imul ebx, 2
    imul ecx, 2
    mov  [arr],   eax
    mov  [arr+4], ebx
    mov  [arr+8], ecx

    push ecx
    push ebx
    push eax
    push fmt2
    call printf
    add  esp, 16

.no_iguales:
    ; ── Ordenamiento Burbuja (ascendente) ────────────────────
    ; Iteración exterior i = 0..1
    mov  esi, 0           ; i = 0

.outer:
    cmp  esi, 2
    jge  .done_sort

    mov  edi, 0           ; j = 0

.inner:
    ; límite interno: j < n-1-i = 2-i
    mov  ecx, 2
    sub  ecx, esi
    cmp  edi, ecx
    jge  .next_outer

    ; Cargar arr[j] y arr[j+1]
    mov  eax, edi
    imul eax, 4
    mov  ebx, [arr + eax]         ; arr[j]
    mov  edx, [arr + eax + 4]     ; arr[j+1]

    cmp  ebx, edx
    jle  .no_swap

    ; Intercambiar
    mov  [arr + eax],     edx
    mov  [arr + eax + 4], ebx

.no_swap:
    inc  edi
    jmp  .inner

.next_outer:
    inc  esi
    jmp  .outer

.done_sort:
    ; Imprimir resultado ordenado
    push dword [arr+8]
    push dword [arr+4]
    push dword [arr]
    push fmt3
    call printf
    add  esp, 16

    xor  eax, eax
    ret
