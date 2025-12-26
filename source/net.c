#include "net.h"
#include "utils.h"
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <errno.h>

int network_create_tcp_socket(void) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1)
    {
        perror("socket creation failed");
        return -1;
    }

    int opt = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    return fd;
}

int network_server_bind_listen(int server_fd, uint16_t port) {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // 监听所有网卡
    server_addr.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        return -1;
    }
    
    if (listen(server_fd, 5) == -1)
    {
        perror("listen failed");
        return -1;
    }
    return 0;
}

int network_client_connect(int client_fd, const char* server_ip, uint16_t port) {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    if (inet_pton(AF_INET, server_ip, &server_addr) <= 0)
    {
        perror("Invalid address/ Address not supported");
        return -1;
    }
    
    if (connect(client_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("Connection failed");
        return -1;
    }
    return 0;
}

uint64_t network_recv_loop(int fd, char* buffer, double timeout) {
    uint64_t total_bytes = 0;
    double start_time = utils_get_current_time();
    ssize_t recv_bytes;

    while (1)
    {
        double current_time = utils_get_current_time();
        if (current_time - start_time >= timeout)
        {
            break;
        }

        recv_bytes = recv(fd, buffer, BUFFER_SIZE, MSG_DONTWAIT);
        if (recv_bytes > 0)
        {
            total_bytes += recv_bytes;
        } else if (recv_bytes == 0)
        {
            break;
        } else {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
            {
                usleep(1000);
                continue;
            }
            perror("recv failed");
            break;
        }
    }

    return total_bytes;
}

uint64_t
network_send_loop(int fd, char* buffer, double timeout) {
    uint64_t total_bytes = 0;
    double start_time = utils_get_current_time();
    ssize_t sent_bytes;

    while (1)
    {
        double current_time = utils_get_current_time();
        if (current_time - start_time >= timeout)
        {
            break;
        }

        sent_bytes = send(fd, buffer, BUFFER_SIZE, 0);
        if (sent_bytes > 0)
        {
            total_bytes += sent_bytes;
        } else {
            perror("send failed");
            break;
        }
    }

    return total_bytes;
}

