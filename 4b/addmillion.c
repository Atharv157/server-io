#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <sys/time.h>
#include <assert.h>


int account_balance = 0;

pthread_mutex_t lock;

double GetTime() {
    struct timeval t;
    int rc = gettimeofday(&t, NULL);
    assert(rc == 0);
    return (double) t.tv_sec*1e3 + (double) t.tv_usec/1e3;
}

void *increment(void *arg)
{   
    int no_of_mils = *((int *)arg);

    for(int i = 0; i < no_of_mils; i++){

        pthread_mutex_lock(&lock);
        for (int i = 0; i < 1000000; i++)
        {
            account_balance++;
        }
        pthread_mutex_unlock(&lock);
    }
}

int main(int argc, char *argv[])
{
    double start_time, end_time;

    start_time = GetTime();

    int threadNum = atoi(argv[1]);
    
    int each_thread_amt = 2048 / threadNum;
    pthread_t th[threadNum];
    int i;
    for (i = 0; i < threadNum; i++)
    {
        if (pthread_create(th + i, NULL, &increment, (void *)&each_thread_amt) != 0)
        {
            perror("Failed to create thread");
            return 1;
        }
        printf("Transaction %d has started\n", i);
    }
    for (i = 0; i < threadNum; i++)
    {
        if (pthread_join(th[i], NULL) != 0)
        {
            return 2;
        }
        printf("Transaction %d has finished\n", i);
    }
    printf("Account Balance is : %d\n", account_balance);

    end_time = GetTime();

    printf("Time spent: %f ms", end_time - start_time);
    return 0;
}