#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>

#define DEFAULT_PORT 5201
#define BUFFER_SIZE (1024 * 8)
#define DEFAULT_TEST_DUR 10
#define MEGABYTE (1024 * 1024) //1MB的字节数

typedef struct {
  uint64_t total_bytes; //传输的总字节数
  double duration; //实际测试时长
  double mbps;
  double mb_per_sec;
} TestResult;

#endif
