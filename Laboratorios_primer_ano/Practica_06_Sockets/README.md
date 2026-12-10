# Práctica 06 — Cliente-Servidor TCP (Sockets POSIX)

## Descripción
Implementación de un sistema **cliente-servidor TCP** en C usando la API de sockets POSIX. El servidor funciona como **eco**: recibe mensajes del cliente, añade `*` al final y los devuelve. Compatible con Linux y Windows.

## Archivos
| Archivo | Descripción |
|---------|-------------|
| `server.c` | Servidor TCP con bucle de eco infinito |
| `client.c` | Cliente TCP interactivo |
| `config.txt` | Archivo de configuración (IP + puerto) |

## Compilar

### Linux
```bash
gcc -Wall -o server server.c
gcc -Wall -o client client.c
```

### Windows (MinGW)
```bash
gcc -Wall -o server server.c -lws2_32
gcc -Wall -o client client.c -lws2_32
```

## Ejecutar (dos terminales)

**Terminal 1 — Servidor:**
```bash
./server 127.0.0.1 3030
# o con archivo de configuración:
./server config.txt
```

**Terminal 2 — Cliente:**
```bash
./client 127.0.0.1 3030
# o con archivo de configuración:
./client config.txt
```

## Flujo de conexión
```
[Cliente]                    [Servidor]
socket()      ─────────▶    socket()
                             bind()
                             listen()
connect()     ─────────▶    accept()
send("hola")  ─────────▶    recv()
recv()        ◀─────────    send("hola*")
close()       ─────────▶    close() → vuelve a accept()
```

## Funciones de sockets usadas
| Función | Descripción |
|---------|-------------|
| `socket()` | Crear el socket |
| `bind()` | Asociar IP:puerto (servidor) |
| `listen()` | Poner en escucha |
| `accept()` | Aceptar conexión entrante |
| `connect()` | Iniciar conexión (cliente) |
| `send()` | Enviar datos |
| `recv()` | Recibir datos |
| `close()` | Cerrar conexión |
| `inet_pton()` | Convertir string IP → binario |
| `htons()` | Convertir puerto a orden de red |
