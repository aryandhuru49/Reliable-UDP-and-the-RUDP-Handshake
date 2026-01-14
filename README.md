# Reliable UDP (RUDP)

An implementation of a custom **Reliable UDP (RUDP)** transport layer that provides TCP-like, connection-oriented behavior on top of UDP. The project replaces standard TCP socket usage with UDP while introducing a custom handshake and packet transport mechanism.

---

## Overview

This implementation transitions networking functionality from TCP to UDP and introduces:
- A custom 3-way handshake for connection setup
- Connection tracking over UDP
- Packet-based send and receive primitives
- Compatibility with existing HTTP and SMTP clients

---

## Implemented Components

### Socket Layer (`src/sans_socket.c`)
- `sans_connect`
- `sans_accept`
- `sans_disconnect`

### Transport Layer (`src/sans_transport.c`)
- `sans_send_pkt`
- `sans_recv_pkt`

---

## RUDP Behavior

### Connection Setup
- Uses `SOCK_DGRAM` with `IPPROTO_UDP`
- Does **not** call `connect`, `listen`, or `accept`
- Implements a custom **3-way handshake** using `sendto` and `recvfrom`
- Stores peer address information to emulate a connection

### Packet Transport
- `sans_send_pkt` transmits data using `sendto`
- `sans_recv_pkt` receives data using `recvfrom`

### Protocol Handling
- TCP traffic behaves identically to previous implementations
- RUDP traffic follows the custom handshake and transport rules

---

## Build

```bash
scons build
```

This produces:
- `sans` – main executable
- `sans-tests` – automated test suite

---

## Run Example

```bash
./sans http client www.example.com 80
```

**Input**
```
GET index.html
```

---

## Debugging

```bash
gdb --args ./sans http client www.example.com 80
```

The same method can be used for test binaries.

---

## Notes

- Preserves existing HTTP and SMTP behavior
- Provides connection-oriented semantics over UDP
- Designed for protocol correctness and reliability testing

---

## Tech

- Language: C
- UDP sockets (`sendto`, `recvfrom`)
- Custom transport and handshake logic
