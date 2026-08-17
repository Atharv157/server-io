#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <pthread.h>
#include <errno.h>

#define BACKLOG 1000
#define BUFFER_SIZE 100
#define MAX_QUEUE_SIZE 1000

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
long queue[MAX_QUEUE_SIZE];
int idx = -1;

void* worker_threads(void*);

void* worker_threads(void* args){
    int connection_fd;
    char * buffer = (char *)malloc(BUFFER_SIZE);
    while(1){
        pthread_mutex_lock(&lock);
        while(idx < 0){
            pthread_cond_wait(&cond, &lock);
        }
        connection_fd = queue[idx];
        idx--;
        pthread_mutex_unlock(&lock);

        read(connection_fd, buffer, BUFFER_SIZE - 1);
        buffer[BUFFER_SIZE] = '\0';

        if(strcmp(buffer, "hello") == 0){
            write(connection_fd, "world", 5);
        }

        if(close(connection_fd) < 0){
            printf("Close Failed\n");
            printf("Error no: %d\n",errno);
        }
    }
}

int main(int argc, char * argv[]){
    if(argc != 3){
        printf("Usage: <port no> <thread_pool_size>...exiting\n");
        exit(1);
    }

    int port = atoi(argv[1]);
    int thread_count = atoi(argv[2]);

    // create, bind a socket which will be used by listener thread 
    int sock_fd;
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(sock_fd < 0){
        printf("Socket Creation failed.\n");
        exit(1);
    }
    else{
        printf("Connection Established with FD: %d\n", sock_fd);
    }

    struct sockaddr_in server_address;

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(port);

    if(bind(sock_fd, (struct sockaddr *)&server_address, (socklen_t)sizeof(server_address)) < 0){
        printf("Bind Failed\n");
        exit(2);
    }

    if(listen(sock_fd, BACKLOG) < 0){
        printf("Listen Failed\n");
        exit(3);
    }
    
    pthread_t threads[thread_count];
    for(int i = 0; i < thread_count; i++){
        pthread_create(threads + i, NULL, &worker_threads, NULL);
    }
    

    while(1){
        int* connection_fd = (int *)malloc(sizeof(int));
        *connection_fd = accept(sock_fd, NULL, NULL);
        // get lock and set the task in the queue
        pthread_mutex_lock(&lock);
        idx++;
        queue[idx] = *connection_fd;
        pthread_mutex_unlock(&lock);

        pthread_cond_signal(&cond);
    }

    return 0;
}