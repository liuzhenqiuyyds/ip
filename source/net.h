#ifndef NET_H
#define NET_H

#include "common.h"
#include <sys/socket.h>
#include <netinet/in.h>

int network_create_tcp_socket(void);
int network_server_bind_listen(int server_fd, uint16_t port);
int network_client_connect(int client_fd, const char* server_ip, uint16_t port);
uint64_t network_recv_loop(int fd, char* buffer, double timeout);
uint64_t network_send_loop(int fd, char* buffer, double timeout);

#endif