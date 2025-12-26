#include "client.h"
#include "net.h"
#include "utils.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>

void client_run(const char* server_ip, uint16_t port, double test_duration) {
    int client_fd = -1;
    char buffer[BUFFER_SIZE];
    uint64_t total_bytes = 0; 
    TestResult result;


    client_fd = network_create_tcp_socket();
    if (client_fd == -1) {
        goto cleanup;
    }

    printf("=== 简易iperf客户端启动 ===\n");
    printf("连接服务端：%s:%d...\n", server_ip, port);

    if (network_client_connect(client_fd, server_ip, port) != 0) {
        goto cleanup;
    }

    memset(buffer, 'A', BUFFER_SIZE);

    printf("已连接服务端，开始发送数据（时长：%.0f秒）...\n", test_duration);

    total_bytes = network_send_loop(client_fd, buffer, test_duration);

    double duration = utils_get_current_time() - (utils_get_current_time() - test_duration);
    utils_calc_rate(total_bytes, duration, &result);

    printf("\n=== 客户端测试结果 ===\n");
    printf("总发送字节数：%llu B (%.2f MB)\n", result.total_bytes, (double)result.total_bytes/MEGABYTE);
    printf("测试时长：%.2f 秒\n", result.duration);
    printf("发送速率：%.2f Mbps (%.2f MB/s)\n", result.mbps, result.mb_per_sec);

cleanup:
    if (client_fd >= 0) close(client_fd);
}