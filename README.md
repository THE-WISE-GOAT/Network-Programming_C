# Network Programming in C

A collection of hands-on network programming experiments and mini-projects written in C, done during my 6th semester to learn the fundamentals of networking, sockets, TCP/UDP communication, client-server architecture, and related system-level concepts.

## What's Inside

| Folder | Description |
|--------|-------------|
| `DayTimeClientServer` | TCP client-server where the client connects to a server and fetches the current system time. A classic starting point for understanding `socket`, `bind`, `listen`, and `connect`. |
| `Block_IO` | Simple blocking I/O TCP client and server. Demonstrates basic request-response communication. |
| `Non Block IO_Simple` | Non-blocking UDP echo server and client using `fcntl` and `O_NONBLOCK`. Shows how to handle I/O without blocking the process. |
| `UDPEcoClientServer` | UDP echo client and server. Connectionless communication using datagrams. |
| `CS_Chat` | Multi-client chat server using `select()` I/O multiplexing. Broadcasts messages from one client to all connected clients. |
| `ConcurrentServer` | Concurrent TCP server implemented three ways: using `fork` (process-based), `pthread` (thread-based), and `select` (I/O multiplexing). Includes a test client. |
| `Select` | `select()` and `poll()` socket demos for monitoring multiple file descriptors. |
| `SocketOptions` | Demonstrates socket options like `SO_RCVBUF` using `getsockopt` and `setsockopt`. |
| `Unix Domain` | Unix domain socket client-server and `socketpair` demo. IPC between parent-child processes without going through the network stack. |
| `Daemon` | Daemon process creation (`daemon.c`, `daemon_process.c`), syslog integration (`syslogdemo.c`), and OS logging (`os_log.c`). |
| `Signal` | Signal handling with `signal()` and `sigaction()`, plus `waitpid()` examples for managing child processes. |
| `Small Utilities Functions` | Standalone utility programs: `fork`, `execlp`, `wait`/`waitpid`, byte order conversion (`htonl`/`ntohl`), host/service name lookup (`gethostbyname`, `getaddrinfo`, `getservbyport`). |
| `Broadcast` | UDP broadcast and multicast sender/receiver programs. Demonstrates `SO_BROADCAST` and multicast group communication. |

## How to Compile

Each folder contains standalone C files. To compile, use `gcc`:

```bash
gcc server.c -o server
gcc client.c -o client
```

Some programs may require specific flags (e.g., `-pthread` for thread-based programs). Check individual source files for details.

## Topics Covered

- **Sockets** — `socket()`, `bind()`, `listen()`, `accept()`, `connect()`
- **TCP vs UDP** — stream-oriented vs datagram-oriented communication
- **Client-Server Model** — request/response, persistent connections, echo services
- **I/O Models** — blocking, non-blocking (`fcntl`, `O_NONBLOCK`)
- **I/O Multiplexing** — `select()`, `poll()`
- **Concurrency** — process-based (`fork`), thread-based (`pthread`), and event-driven (`select`) servers
- **Unix Domain Sockets** — local IPC with `socketpair` and `AF_UNIX`
- **Socket Options** — `SO_RCVBUF`, `SO_BROADCAST`, `setsockopt`/`getsockopt`
- **Daemon Processes** — double-fork, `setsid()`, syslog
- **Signals & Process Control** — `signal()`, `sigaction()`, `waitpid()`
- **Network Utilities** — byte order, hostname resolution, service lookup
- **Broadcast & Multicast** — UDP broadcast (`255.255.255.255`) and multicast group communication

## Disclaimer

These programs were written as part of my 6th semester network programming coursework for learning purposes. They are not production-ready and may lack robust error handling or modern best practices.
