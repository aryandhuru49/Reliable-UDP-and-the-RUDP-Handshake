#include <sys/socket.h>
#include <string.h>
#include <errno.h>
#include "sans.h"
#include "rudp.h"

typedef struct {
    int in_use;
    int sck_fd;
    struct sockaddr_storage remote_addr;
    socklen_t remote_len;
} rudp_conn_t;

extern rudp_conn_t* get_rudp_connection(int sockfd);

int sans_send_pkt(int sockfd, const char* dt_buf, int lenn) {
    rudp_conn_t* enty = get_rudp_connection(sockfd);
    if (enty == NULL) return -1;
    ssize_t nsent = sendto(sockfd, dt_buf, lenn, 0,
                           (struct sockaddr*)&enty->remote_addr,
                           enty->remote_len);
    return (nsent < 0) ? -1 : (int)nsent;
}

int sans_recv_pkt(int sockfd, char* buff, int buf_ln) {
    rudp_conn_t* enty = get_rudp_connection(sockfd);
    if (enty == NULL) return -1;
    struct sockaddr_storage src_addr;
    socklen_t src_len = sizeof(src_addr);
    ssize_t nrecv = recvfrom(sockfd, buff, buf_ln, 0,
                             (struct sockaddr*)&src_addr,
                             &src_len);
    return (nrecv < 0) ? -1 : (int)nrecv;
}
