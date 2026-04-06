#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netdb.h>
#include<sys/ioctl.h>
#include<unistd.h>
#include<errno.h>

int main() {
    //create socket
    int listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(listener == -1) {
        printf("Socket create failed!\n");
        exit(1);
    }

    if (setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int))) {
        perror("setsockopt() failed");
        close(listener);
        return 1;
    }

    //unblocking mode
    unsigned long ul1 = 1;
    ioctl(listener, FIONBIO, &ul1);
    unsigned long ul2 = 1;
    //ioctl(STDIN_FINENO, FIONBIO, &ul2);

    //server address
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(9000);

    //bind
    int bind_ret = bind(listener, (struct sockaddr*)&addr, sizeof(addr));
    if(bind_ret == -1) {
        printf("Bind failed?");
        exit(1);
    }

    //listen
    int listen_ret = listen(listener, 5);
    if(listen_ret == -1) {
        printf("listen Failed?");
        exit(1);
    }

    //accept connection
    int clients[100];
    int numClients = 0;
    while(1) {
        int client = accept(listener, NULL, NULL);
        if (client == -1) {
            if (errno == EWOULDBLOCK) {
                // Loi do dang cho ket noi
                // Bo qua
            } else {
                // Loi khac
            }
        } else {
            printf("New client accepted: %d\n", client);
            clients[numClients] = client;
            numClients++;
            ul1 = 1;
            ioctl(client, FIONBIO, &ul1);
        }
        //receive data
        char buf[1000];
        for(int i = 0; i < numClients; i++) {
            int ret = recv(clients[i], buf, sizeof(buf), 0);
            if (ret == -1) {
                if (errno == EWOULDBLOCK) {
                    // Loi do cho du lieu
                    // Bo qua 
                } else {
                    continue;
                }
            } else {
                if (ret == 0) continue;
                buf[ret] = 0;
                printf("Client %d sent data : %s\n", clients[i], buf);
                char str[3000];
                char *tokens[100];
                int count = 0;
                char *token = strtok(buf, " ");
                while (token != NULL) {
                    tokens[count++] = token;
                    token = strtok(NULL, " ");
                }
                if (count < 2) continue;
                int mssv = atoi(tokens[0]);
                char *ten = tokens[count - 1];
                char ho[1000];
                for (int j = 1; j < count - 1; j++) {
                    ho[j - 1] = tokens[j][0];
                }
                ho[count - 2] = '\0';
                sprintf(str, "%s.%s%d@sis.hust.edu.vn", ten, ho, mssv % 20000000);
                send(clients[i], str, strlen(str), 0);
            }
        }
    }
}