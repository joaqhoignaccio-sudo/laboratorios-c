#ifdef _WIN32
#define _CRT_SECURE_NO_WARNINGS
#include <Winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <arpa/inet.h>
#endif

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*
 * Lee IP y puerto desde un archivo de configuración.
 * Formato: dos líneas — IP en la primera, puerto en la segunda.
 */
void load_config(const char *filepath, char *ip_out, unsigned short *port_out)
{
    FILE *f = fopen(filepath, "r");
    if (f == NULL) {
        printf("No se puede abrir el archivo de configuracion: %s\n", filepath);
        exit(1);
    }
    fscanf(f, "%s", ip_out);
    fscanf(f, "%hu", port_out);
    fclose(f);
}

/*
 * Uso:
 *   ./client <IP> <PORT>       — argumentos directos
 *   ./client <config_file>     — archivo de configuración
 *
 * Ejemplo:
 *   ./client 127.0.0.1 3030
 *   ./client config.txt
 */
int main(int argc, char **argv)
{
    struct sockaddr_in  addr;
    int                 s_id   = -1;
    unsigned short      port   = 3030;
    char                server_ip[64] = "127.0.0.1";
    char                buf[65536];
    char                msg[65534];
    int                 byte_count;
    int                 err_no = 0;

    /* ── Leer configuración ── */
    if (argc == 3) {
        strncpy(server_ip, argv[1], sizeof(server_ip) - 1);
        port = (unsigned short)atoi(argv[2]);
    } else if (argc == 2) {
        load_config(argv[1], server_ip, &port);
    } else {
        printf("Uso: %s <IP> <PORT>  O  %s <config_file>\n", argv[0], argv[0]);
        printf("Conectando a 127.0.0.1:3030 por defecto\n");
    }

#ifdef _WIN32
    WSADATA wsa_data;
    if ((err_no = WSAStartup(MAKEWORD(1, 0), &wsa_data))) {
        printf("WSAStartup error: %d\n", err_no);
        return 1;
    }
#endif

    /* ── Crear socket y conectar ── */
    s_id = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s_id < 0) {
        printf("Error al crear socket\n");
        return 1;
    }

    addr.sin_family = AF_INET;
    addr.sin_port   = htons(port);
    inet_pton(AF_INET, server_ip, &addr.sin_addr);

    if (connect(s_id, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printf("Error al conectar con %s:%d\n", server_ip, port);
        return 1;
    }

    printf("Conectado al servidor %s:%d\n", server_ip, port);
    printf("Escribe un mensaje (o 'salir' para terminar):\n\n");

    /* ── Bucle de mensajes ── */
    while (1) {
        printf("> ");
        fgets(msg, sizeof(msg), stdin);

        /* Eliminar salto de línea */
        int len = (int)strlen(msg);
        if (len > 0 && msg[len - 1] == '\n') msg[len - 1] = '\0';

        if (strcmp(msg, "salir") == 0) break;

        send(s_id, msg, (int)strlen(msg), 0);

        byte_count = recv(s_id, buf, sizeof(buf) - 1, 0);
        if (byte_count <= 0) {
            printf("Servidor desconectado.\n");
            break;
        }
        buf[byte_count] = '\0';
        printf("Respuesta: %s\n\n", buf);
    }

#ifdef _WIN32
    closesocket(s_id);
    WSACleanup();
#else
    close(s_id);
#endif
    printf("Conexion cerrada.\n");
    return 0;
}
