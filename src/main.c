#include <zephyr/kernel.h>
#include <zephyr/net/socket.h>
#include <string.h>
#include <stdio.h>

#define HTTP_PORT 80

static const char http_response[] =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/html; charset=utf-8\r\n"
    "Connection: close\r\n\r\n"
    "<h1>Hello from Zephyr RTOS on ESP32!</h1>";

int main(void)
{
    int serv, client;
    struct sockaddr_in bind_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = htonl(INADDR_ANY),
        .sin_port = htons(HTTP_PORT),
    };

    serv = zsock_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serv < 0) {
        printk("Failed to create socket\n");
        return -1;
    }

    if (zsock_bind(serv, (struct sockaddr *)&bind_addr, sizeof(bind_addr)) < 0) {
        printk("Failed to bind socket\n");
        return -1;
    }

    zsock_listen(serv, 5);
    printk("Server started on port %d. Connect to Wi-Fi using 'wifi connect'\n", HTTP_PORT);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        char rx_buf[256];

        client = zsock_accept(serv, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client < 0) {
            continue;
        }

        /* Read the HTTP request from the browser and send the response */
        zsock_recv(client, rx_buf, sizeof(rx_buf) - 1, 0);
        zsock_send(client, http_response, sizeof(http_response) - 1, 0);
        zsock_close(client);
    }
    return 0;
}

