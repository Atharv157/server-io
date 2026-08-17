#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define PORT 8000
#define BACKLOG 5
#define BUFFER_SIZE 100

int main(){
    int maximum;
    char *buffer = (char *)malloc(BUFFER_SIZE);
    int sock_fd, connection_fd;
    struct sockaddr_in server_address, client_address;
    socklen_t length = sizeof(client_address);
    int active;

    int j;
    int fdarray[BACKLOG + 1], temparray[BACKLOG + 1];
    int last = 0, temparraylast;
    fd_set connection_readfd_set;
    int bytesRead;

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

    // modifications for adding select 
    fdarray[last++] = sock_fd;
    maximum = sock_fd;
    
    while(1){
        FD_ZERO(&connection_readfd_set);
        // construct the fd_set from fdarray;
        for(int i = 0; i < last; i++){
            FD_SET(fdarray[i], &connection_readfd_set);
        }

        active = select(maximum + 1, &connection_readfd_set, NULL, NULL, NULL);
        // printf("active sessions now: %d\n", active);

        if(active == 0){
            // timeout occurred
            continue;
        }
        else if(active < 0){
            printf("Failed for fd: %d\n", maximum);
            printf("Error in select\n");
            exit(4);
        }
        else{
            temparraylast = 0;

            // new connection request arrived
            if(FD_ISSET(sock_fd, &connection_readfd_set)){
                // intentionally adding a sleep statement
                sleep(20);
                connection_fd = accept(sock_fd, (struct sockaddr *)&client_address, &length);

                if(connection_fd < 0){
                    printf("Accept failed\n");
                    continue;
                }
                if(connection_fd > maximum)
                    maximum = connection_fd;
                fdarray[last++] = connection_fd;
            }

            for(int i = 1; i < last; i++){
                if(FD_ISSET(fdarray[i], &connection_readfd_set))
                {
                    bytesRead = read(fdarray[i], buffer, BUFFER_SIZE - 1);
                    buffer[bytesRead] = '\0';

                    if(strcmp(buffer, "hello") == 0){
                        write(fdarray[i], "world", 5);
                    }
                    close(fdarray[i]);
                }
                else{
                    temparray[temparraylast++] = fdarray[i];
                }
            }

            last = 0;
            fdarray[last++] = sock_fd;
            maximum = sock_fd;
            for(j = 0; j < temparraylast; j++){
                if(temparray[j] > maximum)
                    maximum = temparray[j];
                fdarray[last++] = temparray[j];
            }
            
        }  
    }
    return 0;
}