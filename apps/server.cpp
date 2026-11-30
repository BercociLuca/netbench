#include <iostream>
#include <sys/socket.h>   // socket, bind, listen, accept, connect, send, recv
#include <netinet/in.h>   // struct sockaddr_in, htons, INADDR_ANY
#include <netinet/tcp.h>  // TCP_NODELAY
#include <arpa/inet.h>    // inet_pton, inet_ntop
#include <unistd.h>       // close
#include <string.h>       // memset
#include <errno.h>
#include "netbench/socket.h"

int main(){

    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket == -1){
        std::cerr << "Error creating the socket: " << strerror(errno) << "\n";
        return -1;
    }

    int flag = 1;
    if( setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &flag, sizeof(flag)) != 0){
        std::cerr << "Error setting the server socket options: " << strerror(errno) << "\n";
        return -1;
    }
    
    sockaddr_in server_adress;
    memset(&server_adress, 0, sizeof(server_adress));
    server_adress.sin_family = AF_INET;
    server_adress.sin_port = htons(8080);
    server_adress.sin_addr.s_addr = INADDR_ANY;

    if ( bind(server_socket, (struct sockaddr *)&server_adress, sizeof(server_adress)) !=0){
        std::cerr << "Error binding the socket: " << strerror(errno) << "\n";
        return -1;
    }

    if ( listen(server_socket , 10) !=0){
        std::cerr << "Error listening: " << strerror(errno) << "\n";
        return -1;
    }

    int client_connection_socket = accept(server_socket, nullptr, nullptr);
    if( client_connection_socket == -1){
        std::cerr<< "Failed to connect to client: " << strerror(errno) << "\n";
        return -1;
    }

    if( setsockopt(client_connection_socket, IPPROTO_TCP, TCP_NODELAY, &flag, sizeof(flag)) != 0){
        std::cerr << "Error setting the client connection socket options: " << strerror(errno) << "\n";
        return -1;
    }

    uint32_t options[10] = {};

    if( receive_all(client_connection_socket, options, sizeof(options)) == -1){
        std::cerr<< "Error receiving the options list: " << strerror(errno) << "\n";
        return -1;
    }

    for(auto &i:options)
        i=ntohl(i);
    
    size_t nr_pings = static_cast<size_t>(options[0]);

    if( nr_pings > MAX_PINGS + WARMUP){
        std::cerr<< "Error - number of requested pings exceeds "<< MAX_PINGS << "\n";
        return -1;
    }

    char buffer[BUFFER_SIZE]={};

    for(size_t i=0; i<nr_pings; i++){

        if( receive_all(client_connection_socket, buffer, BUFFER_SIZE) == -1){
            std::cerr<< "Error receiving the message: " << strerror(errno) << "\n";
            return -1;
        }

        if ( send_all(client_connection_socket, buffer, BUFFER_SIZE) ==-1 ){
            std::cerr<< "Error transmitting the message: " << strerror(errno) << "\n";
            return -1;
        }
    }


    close(client_connection_socket);
    close(server_socket);

    return 0;
}

