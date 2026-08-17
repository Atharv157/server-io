#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>


pthread_mutex_t lock;

int account_balance = 0;

void *increment()
{   
    pthread_mutex_lock(&lock);

    for (int i = 0; i < 1000000; i++)
    {
        account_balance++;
    }

    pthread_mutex_unlock(&lock);
}

int main(int argc, char *argv[])
{   
    if(pthread_mutex_init(&lock, NULL) != 0){
        printf("Lock initialization failed\n");
        return 3;
    }
        
    int threadNum = 10;
    pthread_t th[threadNum];
    int i;
    for (i = 0; i < threadNum; i++)
    {
        if (pthread_create(th + i, NULL, &increment, NULL) != 0)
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
    return 0;
}