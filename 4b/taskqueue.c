#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#define MAX_QUEUE_SIZE 10000
// global locks
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

struct Task{
 long time;
 char type;
};

int terminate = 0;
int idx = -1;
struct Task* queue[MAX_QUEUE_SIZE];

// Global variables
long sum = 0;
long odd = 0;
long even = 0;
long min = INT_MAX;
long max = INT_MIN;
bool done = false;

void* worker_thread(void *arg);

void* worker_thread(void *arg)
{   
    while(1){

        pthread_mutex_lock(&mutex);

        while(idx < 0 && !terminate){
            pthread_cond_wait(&cond, &mutex);
        }
        if (idx < 0 && terminate) {
            pthread_mutex_unlock(&mutex);
            pthread_exit(NULL);
        }

        struct Task* t = queue[idx];
        int sleeptime = t->time;
        char type = t->type;
        idx--;
        pthread_mutex_unlock(&mutex);

        if(type == 'p'){
            pthread_mutex_lock(&lock);
            sum += sleeptime;

            if (sleeptime % 2 == 1)
            {   
                odd++;
            }
            else
            {   
                even++;
            }

            if (sleeptime < min)
            {
                min = sleeptime;
            }

            if (sleeptime > max)
            {   
                max = sleeptime;
            }
            pthread_mutex_unlock(&lock);
        }
        
        sleep(sleeptime);

    }
        
}

int main(int argc, char *argv[])
{   
    if (argc != 3)
    {
        printf("Usage: sum <infile> <no of threads in pool>\n");
        exit(EXIT_FAILURE);
    }
    
    char *fn = argv[1];
    // Read from file
    FILE *fin = fopen(fn, "r");
    long t;
    fscanf(fin, "%ld\n", &t);

    // creating a queue for worker threads
    long threadCount = atoi(argv[2]);
    pthread_t threads[threadCount];


    for(int i = 0; i < threadCount; i++)
        if(pthread_create(threads + i, NULL, &worker_thread, NULL)!= 0){
            printf("Error while creating a thread...exiting\n");
            exit(1);
        }

    printf("The number of tasks are : %ld \n", t);
    char type;
    long num;
    while (fscanf(fin, "%c %ld\n", &type, &num) == 2)
    {
        if (type == 'p' || type == 'w')
        { // processing task
            pthread_mutex_lock(&mutex);
            idx++;

            struct Task *temp = (struct Task*)malloc(sizeof(struct Task));
            temp->time = num;
            temp->type = type;
            queue[idx] = temp;

            pthread_cond_signal(&cond);
            pthread_mutex_unlock(&mutex);
        }
        else
        {
            printf("ERROR: Type Unrecognizable: '%c'\n", type);
            exit(EXIT_FAILURE);
        }
    }

    // set terminate signal
    terminate = 1;
    pthread_cond_broadcast(&cond);
    for(int i = 0; i < threadCount; i++)
        pthread_join(threads[i], NULL);


    fclose(fin);
    // Print global variables
    printf("%ld %ld %ld %ld %ld\n", sum, odd, even, min, max);

    pthread_mutex_destroy(&lock);
    pthread_mutex_destroy(&mutex);

    pthread_cond_destroy(&cond);
    return (EXIT_SUCCESS);
}
