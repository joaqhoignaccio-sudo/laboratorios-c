; ─────────────────────────────────────────────────────────────────
; reverse_digits.asm — Inversión de dígitos
; Dado N = 123  →  V = 321
;
; Compilar (Linux 32-bit):
;   nasm -f elf32 reverse_digits.asm -o reverse_digits.o
;   ld -m elf_i386 reverse_digits.o -o reverse_digits
;   ./reverse_digits
;
; Compilar con printf (requiere libc):
;   nasm -f elf32 reverse_digits.asm -o reverse_digits.o
;   gcc -m32 reverse_digits.o -o reverse_digits
; ─────────────────────────────────────────────────────────────────

section .data
    N   dd 123
    fmt db "N = %d  -->  V = %d", 10, 0   ; formato printf

section .text
    global main
    extern printf

; ────────────────────────────────────────────────────────────────
; Algoritmo:
;   eax = N
;   ebx = V = 0
;   Bucle:
;       edx = eax mod 10   (dígito más a la derecha)
;       eax = eax / 10     (cociente)
;       ebx = ebx * 10 + edx
;   Hasta eax = 0
; ────────────────────────────────────────────────────────────────

main:
    mov  eax, [N]      ; eax = 123
    xor  ebx, ebx      ; ebx = V = 0

.bucle:
    xor  edx, edx      ; limpiar edx antes de div
    mov  ecx, 10
    div  ecx           ; eax = cociente, edx = residuo (dígito)

    imul ebx, 10       ; desplazar V una posición a la izquierda
    add  ebx, edx      ; agregar el dígito extraído

    test eax, eax      ; ¿quedan dígitos?
    jnz  .bucle        ; si eax != 0, continuar

    ; Imprimir resultado
    push ebx           ; V (resultado)
    push dword [N]     ; N (original)
    push fmt
    call printf
    add  esp, 12

    ; Paso a paso con N = 123:
    ; Iter 1: eax=12,  edx=3,  ebx=0*10+3 = 3
    ; Iter 2: eax=1,   edx=2,  ebx=3*10+2 = 32
    ; Iter 3: eax=0,   edx=1,  ebx=32*10+1 = 321  → fin

    xor  eax, eax
    ret
