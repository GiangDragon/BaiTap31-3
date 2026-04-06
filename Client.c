#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

int main(int argc, char* argv[]) {
    //tao socket
    int client_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    //thong tin server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(9000);

    //ketnoi toi sv
    int connect_ret = connect(
        client_socket, 
        (struct sockaddr*) &server_addr, 
        sizeof(server_addr)
    );
    if(connect_ret < 0) exit(1);
    else printf("Connected to server : %s:%s\n", argv[1], argv[2]);
    
    //send data to sv
    char buf[1000], hoten[100], mssv[20];
    printf("Nhap ho ten : "); 
    fgets(hoten, 100, stdin);
    printf("Nhap mssv : ");
    fgets(mssv, 20, stdin);
    sprintf(buf, "%s %s", mssv, hoten);
    send(client_socket, buf, strlen(buf) - 1, 0);

    //receive email
    char rcv[2000];
    int ret = recv(client_socket, rcv, sizeof(rcv), 0);
    rcv[ret] = 0;
    printf("%s\n", rcv);
    close(client_socket);
    return 0;
}