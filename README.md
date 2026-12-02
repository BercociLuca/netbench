# Netbench

## Description

Netbench is a simple CLI latency test tool. It measures the RTT (Round-Trip Time) of a configurable number of messages (1 to 10000) between the server and the client. We measure only RTT because measuring one way delay would require synchronized clocks. A message consists of the client sending 1 KB of randomly generated data to the server and receiving a copy of the same data. A warmup of 100 messages will be sent and not timed so our RTTs are not affected by a cold start due to lazy symbol binding, page faults, cold caches or CPU idle states. The sockets are configured with TCP_NODELAY so that data packets are sent out immediately instead of waiting to buffer small packets together. The client will display max/min/average/p99 of the RTTs and the number of messages where the server didn't manage to send back the correct data.

```console
Average: 6.61161
Min: 4.88
Max: 247.561
P99: 7.71
Number of failures:0
```

## Build

You will need cmake (at least version 3.16) and a C++ compiler like gcc or clang.

After you downloaded Netbench open the terminal in the folder where it is located and build it with the following commands:

```console
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Usage

Open a terminal and run the server:

```console
./build/apps/netbench_server
```

After that open another terminal and run the client setting the number of messages:

```console
./build/apps/netbench_client        # default number of messages - 100
./build/apps/netbench_client 5000   # number of messages set to 5000
```

## Limitations

- Linux only
- requires that the client and server run on the same machine
- hardcoded server address (127.0.0.1) and port (8080)
- server accepts only one client