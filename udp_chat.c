#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>

int main(int argc, char* argv[]) {
    // Tạo socket theo giao thức UDP
    int sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    
    //non blocking
    unsigned long ul = 1;
    ioctl(sock, FIONBIO, &ul);

    //bind port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(atoi(argv[1]));
    bind(sock, (struct sockaddr *)&addr, sizeof(addr));

    //receiver address
    struct sockaddr_in recv_addr;
    recv_addr.sin_family = AF_INET;
    recv_addr.sin_addr.s_addr = inet_addr(argv[2]);
    recv_addr.sin_port = htons(atoi(argv[3]));

    while(1) {
        char buf[256];
        printf("Enter message: ");
        if (fgets(buf, sizeof(buf), stdin) != NULL) {
            sendto(sock, buf, strlen(buf), 0, (struct sockaddr *)&recv_addr, sizeof(recv_addr));
        }

        char recv_buf[256];
        struct sockaddr_in from_addr;
        socklen_t from_len = sizeof(from_addr);

        int n = recvfrom(sock, recv_buf, sizeof(recv_buf) - 1, 0,(struct sockaddr *)&from_addr, &from_len);
        if (n > 0) {
            recv_buf[n] = '\0';
            printf("\n[Received] %s\n", recv_buf);
        } else {
        }
    }

    close(sock);
    return 0;
}