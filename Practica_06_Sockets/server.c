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
 * Formato del archivo (dos líneas):
 *   127.0.0.1
 *   3030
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
 *   ./server <IP> <PORT>       — argumentos directos
 *   ./server <config_file>     — archivo de configuración
 *
 * Ejemplo:
 *   ./server 127.0.0.1 3030
 *   ./server config.txt
 *
 * El servidor corre en bucle infinito:
 *   1. Espera conexión del cliente
 *   2. Recibe mensajes y los devuelve con un '*' al final (eco)
 *   3. Cierra la conexión y espera la siguiente
 */
int main(int argc, char **argv)
{
    struct sockaddr_in  addr;
    struct sockaddr_in  client_addr;
    char                cl_addr_str[INET_ADDRSTRLEN + 1];
    int                 s_id    = -1;
    int                 cl_s_id = -1;
    unsigned short      port    = 3030;
    char                server_ip[64] = "0.0.0.0";
    char                buf[65536];
    int                 byte_count;
    int                 err_no = 0;
#ifdef _WIN32
    int cl_addr_len = 0;
#else
    unsigned int cl_addr_len = 0;
#endif

    /* ── Leer configuración ── */
    if (argc == 3) {
        strncpy(server_ip, argv[1], sizeof(server_ip) - 1);
        port = (unsigned short)atoi(argv[2]);
    } else if (argc == 2) {
        load_config(argv[1], server_ip, &port);
    } else {
        printf("Uso: %s <IP> <PORT>  O  %s <config_file>\n", argv[0], argv[0]);
        printf("Usando valores por defecto: IP=0.0.0.0, PORT=3030\n");
    }

    printf("Servidor iniciando en %s:%d\n", server_ip, port);

#ifdef _WIN32
    WSADATA wsa_data;
    if ((err_no = WSAStartup(MAKEWORD(1, 0), &wsa_data))) {
        printf("WSAStartup error: %d\n", err_no);
        return 1;
    }
#endif

    /* ── Crear socket ── */
    s_id = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s_id < 0) {
        printf("Error al crear socket\n");
        return 1;
    }

    addr.sin_family      = AF_INET;
    addr.sin_port        = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(s_id, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printf("Error en bind\n");
        return 1;
    }

    if (listen(s_id, 5) < 0) {
        printf("Error en listen\n");
        return 1;
    }

    printf("Servidor escuchando... (Ctrl+C para salir)\n\n");

    /* ── Bucle principal ── */
    while (1) {
        cl_addr_len = sizeof(client_addr);
        cl_s_id = accept(s_id, (struct sockaddr *)&client_addr, &cl_addr_len);
        if (cl_s_id < 0) {
            printf("Error en accept\n");
            continue;
        }

        inet_ntop(AF_INET, &client_addr.sin_addr, cl_addr_str, sizeof(cl_addr_str));
        printf("Cliente conectado: %s:%d\n",
               cl_addr_str, ntohs(client_addr.sin_port));

        /* Eco: recibir y devolver con '*' al final */
        while ((byte_count = recv(cl_s_id, buf, sizeof(buf) - 2, 0)) > 0) {
            buf[byte_count]     = '*';
            buf[byte_count + 1] = '\0';
            printf("Recibido: %s\n", buf);
            send(cl_s_id, buf, byte_count + 1, 0);
        }

        printf("Cliente desconectado.\n\n");
#ifdef _WIN32
        closesocket(cl_s_id);
#else
        close(cl_s_id);
#endif
    }

#ifdef _WIN32
    closesocket(s_id);
    WSACleanup();
#else
    close(s_id);
#endif
    return 0;
}
