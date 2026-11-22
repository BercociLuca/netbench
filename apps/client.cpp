#include <iostream>
#include <sys/socket.h>   // socket, bind, listen, accept, connect, send, recv
#include <netinet/in.h>   // struct sockaddr_in, htons, INADDR_ANY
#include <netinet/tcp.h>  // TCP_NODELAY
#include <arpa/inet.h>    // inet_pton, inet_ntop
#include <unistd.h>       // close
#include <string.h>       // memset
#include <time.h>         // clock_gettime, struct timespec
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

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

int main(){
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(client_socket == -1){
        std::cerr << "Error creating the socket: " << strerror(errno) << "\n";
        return -1;
    }

    int flag = 1;
    if( setsockopt(client_socket, IPPROTO_TCP, TCP_NODELAY, &flag, sizeof(flag)) != 0){
        std::cerr << "Error setting the client socket options: " << strerror(errno) << "\n";
        return -1;
    }

    sockaddr_in server_adress;
    memset(&server_adress, 0, sizeof(server_adress));
    server_adress.sin_family = AF_INET;
    server_adress.sin_port = htons(8080);
    if ( inet_pton(AF_INET, "127.0.0.1", &server_adress.sin_addr) != 1 ){
        std::cerr << "Error setting the server adress " << "\n";
        return -1;
    }

    if ( connect(client_socket, (struct sockaddr*)&server_adress, sizeof(server_adress)) == -1 ){
        std::cerr << "Error connecting to the server: " << strerror(errno) << "\n";
        return -1;
    }

    const char* message = "Hello, there!";

    if ( send_all(client_socket, message, 14) ==-1 ){
        std::cerr<< "Error transmitting the message: " << strerror(errno) << "\n";
        return -1;
    }

    close(client_socket);

    return 0;
}