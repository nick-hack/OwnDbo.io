#ifndef CACHE_H
#define CACHE_H

#define CACHE_SIZE 4
#define PAGE_SIZE 4096

typedef struct
{
    int pageNumber;

    char data[PAGE_SIZE];

    int isUsed;

} CachePage;

void cache_put(int pageNumber, const char* data);

void cache_get(int pageNumber);

void cache_display();

#endif