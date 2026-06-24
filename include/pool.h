#ifndef POOL_H
#define POOL_H

#define MAX_CONNECTIONS 5

typedef struct
{
    int connectionId;

    int inUse;

} Connection;

void initialize_pool();

int get_connection();

void release_connection(int connectionId);

void show_pool_status();

#endif