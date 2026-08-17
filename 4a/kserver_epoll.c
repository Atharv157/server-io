#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/epoll.h>

#define PORT 8000
#define BACKLOG 5
#define BUFFER_SIZE 100

int main(){
    char *buffer = (char *)malloc(BUFFER_SIZE);
    int sock_fd, connection_fd;
    struct sockaddr_in server_address, client_address;
    socklen_t length = sizeof(client_address);
    struct epoll_event ev, events[BACKLOG + 1];
    int epoll_fd, activity;

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(sock_fd < 0){
        printf("Socket Call failed\n");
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

    ev.events = EPOLLIN;
    ev.data.fd = sock_fd;
    
    epoll_fd = epoll_create1(0);
    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, sock_fd, &ev);

    while(1){
        activity = epoll_wait(epoll_fd, events, BACKLOG + 1, -1);
        
        // intentionally adding sleep
        sleep(10);
        
        if(activity){
            for(int i = 0; i < activity; i++){
                if(events[i].data.fd == sock_fd){
                    connection_fd = accept(sock_fd, (struct sockaddr *)&client_address, &length);
                    if(connection_fd < 0){
                        printf("%d", connection_fd);
                        printf("Accept failed\n");
                        continue;
                    }

                    struct epoll_event evt;
                    evt.events = EPOLLIN;
                    evt.data.fd = connection_fd;
                    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, connection_fd, &evt);
                }
                else{
                    read(events[i].data.fd, buffer, BUFFER_SIZE - 1);
                    buffer[BUFFER_SIZE] = '\0';

                    if(strcmp(buffer, "hello") == 0){
                        write(events[i].data.fd, "world", 5);
                    }
                    epoll_ctl(epoll_fd, EPOLL_CTL_DEL, events[i].data.fd, &ev);
                    close(events[i].data.fd);
                }
            }
        }
    }
    

    return 0;
}