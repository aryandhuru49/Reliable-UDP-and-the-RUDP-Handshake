#ifndef RUDP_H
#define RUDP_H

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

#ifndef IPPROTO_RUDP
#define IPPROTO_RUDP 0xFD
#endif

#define SYN 0x01
#define ACK 0x02

typedef struct {
    unsigned char type;
    unsigned int seqnum;
} rudp_packet_t;

typedef struct {
    int in_use;
    int sck_fd;
    struct sockaddr_storage remote_addr;
    socklen_t remote_len;
} rudp_conn_t;

rudp_conn_t* get_rudp_connection(int sockfd);

#endif
