#include <stdio.h>
#include <string.h>

#include "cache.h"

CachePage cache[CACHE_SIZE];

void cache_put(int pageNumber, const char* data)
{
    int i;

    for(i=0;i<CACHE_SIZE;i++)
    {
        if(cache[i].isUsed == 0)
        {
            cache[i].pageNumber = pageNumber;

            strcpy(cache[i].data,data);

            cache[i].isUsed = 1;

            printf("Page %d added to cache slot %d\n",
                    pageNumber,
                    i);

            return;
        }
    }

    printf("Cache Full\n");
}

void cache_get(int pageNumber)
{
    int i;

    for(i=0;i<CACHE_SIZE;i++)
    {
        if(cache[i].isUsed &&
           cache[i].pageNumber == pageNumber)
        {
            printf("\nCache Hit\n");

            printf("Page %d = %s\n",
                    pageNumber,
                    cache[i].data);

            return;
        }
    }

    printf("\nCache Miss\n");
}

void cache_display()
{
    int i;

    printf("\n----- CACHE -----\n");

    for(i=0;i<CACHE_SIZE;i++)
    {
        if(cache[i].isUsed)
        {
            printf("Slot %d : Page %d : %s\n",
                    i,
                    cache[i].pageNumber,
                    cache[i].data);
        }
        else
        {
            printf("Slot %d : Empty\n",i);
        }
    }
}