#include "common.h"
#include "server.h"
#include "client.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static void print_usage(const char* prog_name){
    fprintf(stderr, "简易iperf工具 - 工程化版本\n");
    fprintf(stderr, "用法：\n");
    fprintf(stderr, "  服务端：%s -s [--port 端口] [--time 时长]\n", prog_name);
    fprintf(stderr, "  客户端：%s -c <服务器IP> [--port 端口] [--time 时长]\n", prog_name);
    fprintf(stderr, "参数说明：\n");
    fprintf(stderr, "  -s          以服务端模式运行\n");
    fprintf(stderr, "  -c <IP>     以客户端模式运行,指定服务端IP\n");
    fprintf(stderr, "  --port      指定端口（默认：%d)\n", DEFAULT_PORT);
    fprintf(stderr, "  --time      指定测试时长（秒，默认：%d)\n", DEFAULT_TEST_DUR);
    fprintf(stderr, "示例：\n");
    fprintf(stderr, "  服务端：%s -s --port 5201 --time 10\n", prog_name);
    fprintf(stderr, "  客户端：%s -c 192.168.1.100 --port 5201 --time 10\n", prog_name);
}

int main(int argc, char* argv[]){
    uint16_t port = DEFAULT_PORT;
    double test_duration = DEFAULT_TEST_DUR;
    int is_server = 0;
    char* server_ip = NULL;

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-s") == 0)
        {
            is_server = 1;
        } 
        else if (strcmp(argv[i], "-c") == 0){
            if (i + 1 >= argc) {
                fprintf(stderr, "错误: 缺少服务器IP地址。\n");
                print_usage(argv[0]);
                return EXIT_FAILURE;
            }
            server_ip = argv[++i];
        }
        else if (strcmp(argv[i], "--port") == 0){
            if (i + 1 >= argc)
            {
                fprintf(stderr, "错误：缺少端口号。\n");
                print_usage(argv[0]);
                return EXIT_FAILURE;
            }
            port = atoi(argv[++i]);
            if (port <= 0 || port > 65535)
            {
                fprintf(stderr, "错误：无效的端口号 %s。\n", argv[i]);
                return EXIT_FAILURE;
            }
        }
        else if (strcmp(argv[i], "--time") == 0){
            if (i + 1 >= argc)
            {
                fprintf(stderr, "错误：缺少测试时长。\n");
                print_usage(argv[0]);
                return EXIT_FAILURE;
            }
            test_duration = atof(argv[++i]);
            if (test_duration <= 0)
            {
                fprintf(stderr, "错误: 测试时长必须大于0! %s。\n", argv[i]);
                return EXIT_FAILURE;
            }
        }
        else
        {
            fprintf(stderr, "错误: 未知参数 %s。\n", argv[i]);
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    if (is_server)
    {
        server_run(port, test_duration);
    }
    else if (server_ip != NULL)
    {
        client_run(server_ip, port, test_duration);
    }
    else
    {
        fprintf(stderr, "错误: 必须指定服务端模式(-s)或客户端模式(-c <IP>)。\n");
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}