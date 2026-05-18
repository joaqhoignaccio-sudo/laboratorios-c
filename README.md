# 🖥️ Laboratorios de Programación en C — Universidad

Repositorio de prácticas universitarias de **Programación en Sistemas** y **Redes**.  
Lenguajes: C · NASM x86 Assembly

---

## 📁 Estructura

| Carpeta | Práctica | Tema |
|---------|----------|------|
| `Practica_03_Matrices/` | Práctica 3 | Matrices dinámicas + formato CSR (sparse) |
| `Practica_04_BoolVector/` | Práctica 4 | Vector booleano (bits empaquetados) |
| `Practica_05_Huffman/` | Práctica 5 | Algoritmo de Huffman — compresión de texto |
| `Practica_06_Sockets/` | Práctica 6 | Cliente-servidor TCP con sockets POSIX |
| `Extra_NASM/` | Extra | Programas en ensamblador x86 (NASM) |

---

## ⚙️ Compilar y ejecutar

```bash
# C — compilar cualquier archivo
gcc -Wall -o programa archivo.c && ./programa

# Sockets (dos terminales)
gcc -Wall -o server server.c && ./server 127.0.0.1 3030
gcc -Wall -o client client.c && ./client 127.0.0.1 3030

# NASM x86 (Linux 32-bit)
nasm -f elf32 archivo.asm -o archivo.o
ld -m elf_i386 archivo.o -o programa
./programa
```

---

## 🧠 Autor

**Joaqho** — Estudiante de Ciencias de la Computación  
Helsinki · C · NASM · Python · Redes

---

> Prácticas realizadas durante el curso universitario de Programación en Sistemas.
# laboratios-c
