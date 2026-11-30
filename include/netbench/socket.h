#pragma once
#include <sys/socket.h>   // socket, bind, listen, accept, connect, send, recv
#include <sys/types.h>
#include <cerrno>
#include <cstddef>

constexpr size_t BUFFER_SIZE=1024;
constexpr size_t WARMUP=100;
constexpr size_t MAX_PINGS=10000;
constexpr size_t DEFAULT_PINGS=100;

ssize_t send_all(int fd, const void *buf, size_t len);

int receive_all(int fd, void *buf, size_t len);
