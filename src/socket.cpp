#include "netbench/socket.h"
#include <sys/socket.h>   // socket, bind, listen, accept, connect, send, recv
#include <sys/types.h>
#include <cerrno>
#include <cstddef>



ssize_t send_all(int fd, const void *buf, size_t len) {
    size_t sent = 0;
    while (sent < len) {
        ssize_t n = send(fd, (const char *)buf + sent, len - sent, 0);
        if (n < 0) {
            if (errno == EINTR) continue;   // interrupted, retry
            return -1;                       // real error
        }
        sent += n;
    }
    return sent;
}

int receive_all(int fd, void *buf, size_t len) {
    size_t received = 0;
    while (received < len) {
        ssize_t n = recv(fd, (char*)buf + received, len - received, 0);
        if (n < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (n == 0) return -1;   // peer closed before sending everything
        received += n;
    }
    return 0;
}