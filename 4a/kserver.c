#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8000
#define BACKLOG 5
#define BUFFER_SIZE 100

int main(){
    char *buffer = (char *)malloc(BUFFER_SIZE);
    int sock_fd, connection_fd;
    struct sockaddr_in server_address, client_address;
    socklen_t length = sizeof(client_address);

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(sock_fd < 0){
        printf("Socket Creation failed\n");
        exit(1);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);


    if(bind(sock_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0){
        printf("Bind Failed\n");
        exit(2);
    }

    if(listen(sock_fd, BACKLOG) < 0){
        printf("Listen Failed\n");
        exit(3);    
    }

    while(1){
        connection_fd = accept(sock_fd, (struct sockaddr *)&client_address, &length);

        //intentionally sleeping, to create the error
        sleep(10);

        if(connection_fd < 0){
            printf("%d", connection_fd);
            printf("Accept failed\n");
            continue;
        }

        read(connection_fd, buffer, BUFFER_SIZE - 1);
        buffer[BUFFER_SIZE] = '\0';

        if(strcmp(buffer, "hello") == 0){
            write(connection_fd, "world", 5);
        }
        
        close(connection_fd);
    }
    

    return 0;
}