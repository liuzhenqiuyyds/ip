#include "server.h"
#include "net.h"
#include "utils.h"
#include <unistd.h>
#include <stdio.h>
#include <arpa/inet.h>

void server_run(uint16_t port, double test_duration) {
    int server_fd = -1, client_fd = -1;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    uint64_t total_bytes = 0;
    TestResult result;

    server_fd = network_create_tcp_socket();
    if (server_fd == -1)
    {
        goto cleanup;
    }

    if (network_server_bind_listen(server_fd, port) != 0)
    {
        goto cleanup;
    }

    printf("=== 简易iperf服务端启动 ===\n");
    printf("监听端口：%d\n", port);
    printf("等待客户端连接...\n");
    
    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
    if (client_fd == -1)
    {
        perror("accept failed");
        goto cleanup;
    }

    printf("客户端已连接：%s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
    printf("开始测试（时长：%.0f秒）...\n", test_duration);

    total_bytes = network_recv_loop(client_fd, buffer, test_duration);

    double duration = utils_get_current_time() - (utils_get_current_time() - test_duration);
    utils_calc_rate(total_bytes, duration, &result);

    printf("\n=== 服务端测试结果 ===\n");
    printf("总接收字节数：%llu B (%.2f MB)\n", result.total_bytes, (double)result.total_bytes/MEGABYTE);
    printf("测试时长：%.2f 秒\n", result.duration);
    printf("接收速率：%.2f Mbps (%.2f MB/s)\n", result.mbps, result.mb_per_sec);
    

cleanup:
    if (client_fd >= 0) close(client_fd);
    if (server_fd >= 0) close(server_fd);
}