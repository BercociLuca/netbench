#include <iostream>
#include <sys/socket.h>   // socket, bind, listen, accept, connect, send, recv
#include <netinet/in.h>   // struct sockaddr_in, htons, INADDR_ANY
#include <netinet/tcp.h>  // TCP_NODELAY
#include <arpa/inet.h>    // inet_pton, inet_ntop
#include <unistd.h>       // close
#include <string.h>       // memset
#include <time.h>         // clock_gettime, struct timespec
#include <stdlib.h>
#include <errno.h>
#include <vector>
#include <random>
#include "netbench/socket.h"
#include "netbench/stats.h"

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

    std::random_device dev;
    std::mt19937 rng(dev());
    std::uniform_int_distribution<> distribution(0, 25);
    int nr_pings = 10;
    int failures = 0;
    char message[BUFFER_SIZE];
    char buffer[BUFFER_SIZE] = {};
    std::vector<double> timings_us(nr_pings);
    struct timespec start, end;

    for(int i=0; i<BUFFER_SIZE; i++)
        message[i] = 'a' + distribution(rng);

    for(int i = 0; i < nr_pings; i++){
        clock_gettime(CLOCK_MONOTONIC, &start);

        if ( send_all(client_socket, message, BUFFER_SIZE) ==-1 ){
            std::cerr<< "Error transmitting the message: " << strerror(errno) << "\n";
            return -1;
        }

        if( receive_all(client_socket, buffer, BUFFER_SIZE) == -1){
            std::cerr<< "Error receiving: " << strerror(errno) << "\n";
            return -1;
        }

        clock_gettime(CLOCK_MONOTONIC, &end);

        if(memcmp(buffer, message, BUFFER_SIZE) != 0)
            failures++;

        long elapsed_ns = (end.tv_sec - start.tv_sec) * 1000000000L + (end.tv_nsec - start.tv_nsec);
        timings_us[i] = elapsed_ns / 1000.0;
    }

    close(client_socket);

    std::cout<<"\n";
    for(auto i:timings_us)
        std::cout<<i<<" ";
    
    std::cout<<"\n"<<average(timings_us).value_or(-1.0);
    std::cout<<"\n"<<"Number of failures:"<<failures<<"\n";

    return 0;
}