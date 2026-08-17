#include "functions.h"
#include "functionslist.h"
#include <stdlib.h>
#include "src/civetweb.c"
#include "civetweb.h"

int main(int argc, char *argv[]){
    if(argc != 3){
        printf("Usage <port> <num_threads>\n");
        exit(1);
    }

    int threads = atoi(argv[1]);

    const char *options[] = {
       "listening_ports", argv[0],
       "num_threads", argv[1],
       NULL
     };

    struct mg_context *ctx = mg_start(NULL, NULL, options);
    if(ctx == NULL){
        printf("mg_start failed...exiting\n");
        exit(EXIT_FAILURE);
    }
    else{
        printf("Works\n");
    }

    return 0;
}