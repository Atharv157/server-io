#!/bin/bash
if [ "$#" -ne 2 ]; then
    echo "Usage: $0 <server_ip> <server_port>"
    exit 1
fi

SERVER_IP=$1
SERVER_PORT=$2
gcc stress-client.c -o stress-client

if [ $? -ne 0 ]; then
    echo "Compilation of stress-client.c failed"
    exit 1
fi

loads=(10 50 100 500 1000 5000 10000 20000 25000 50000 75000)

printf "\nNUM_CLIENTS,Execution time(ms)" >> results.csv
for j in "${loads[@]}"; do
    NUM_CLIENTS=$j
    echo "Starting $NUM_CLIENTS clients to connect to $SERVER_IP:$SERVER_PORT"

    start_time=$(date +%s%N)

    for ((i = 1; i <= $NUM_CLIENTS; i++)); do
        echo "Starting client #$i"
        ./stress-client $SERVER_IP $SERVER_PORT $i &
    done

    wait 
    echo "All clients have finished for load-$NUM_CLIENTS"

    end_time=$(date +%s%N)
    execution_time=$((end_time - start_time))
    execution_time_in_milliseconds=$(echo "scale=3; $execution_time / 1000000" | bc)

    printf "\n$NUM_CLIENTS,$execution_time_in_milliseconds" >> results.csv

done





