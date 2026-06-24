#include <stdio.h>

#include "lock.h"

int sharedLock = 0;
int exclusiveLock = 0;

void acquire_shared_lock()
{
    if (exclusiveLock)
    {
        printf("Cannot acquire shared lock. Exclusive lock exists.\n");
        return;
    }

    sharedLock++;

    printf("Shared lock acquired.\n");
}

void acquire_exclusive_lock()
{
    if (sharedLock || exclusiveLock)
    {
        printf("Cannot acquire exclusive lock.\n");
        return;
    }

    exclusiveLock = 1;

    printf("Exclusive lock acquired.\n");
}

void release_lock()
{
    if (sharedLock > 0)
    {
        sharedLock--;
    }

    exclusiveLock = 0;

    printf("Lock released.\n");
}

void show_lock_status()
{
    printf("\n----- LOCK STATUS -----\n");

    printf("Shared Locks    : %d\n", sharedLock);

    printf("Exclusive Lock  : %s\n",
           exclusiveLock ? "YES" : "NO");
}