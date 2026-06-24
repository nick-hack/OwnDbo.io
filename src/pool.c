#include <stdio.h>

#include "pool.h"

Connection pool[MAX_CONNECTIONS];

void initialize_pool()
{
    int i;

    for(i=0;i<MAX_CONNECTIONS;i++)
    {
        pool[i].connectionId = i + 1;

        pool[i].inUse = 0;
    }

    printf("Connection Pool Initialized\n");
}

int get_connection()
{
    int i;

    for(i=0;i<MAX_CONNECTIONS;i++)
    {
        if(pool[i].inUse == 0)
        {
            pool[i].inUse = 1;

            printf("Connection %d allocated\n",
                   pool[i].connectionId);

            return pool[i].connectionId;
        }
    }

    printf("No free connections available\n");

    return -1;
}

void release_connection(int connectionId)
{
    int i;

    for(i=0;i<MAX_CONNECTIONS;i++)
    {
        if(pool[i].connectionId == connectionId)
        {
            pool[i].inUse = 0;

            printf("Connection %d released\n",
                   connectionId);

            return;
        }
    }

    printf("Connection not found\n");
}

void show_pool_status()
{
    int i;

    printf("\n----- CONNECTION POOL -----\n\n");

    for(i=0;i<MAX_CONNECTIONS;i++)
    {
        printf("Connection %d : %s\n",
               pool[i].connectionId,
               pool[i].inUse ? "BUSY" : "FREE");
    }
}