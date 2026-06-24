#include <stdio.h>
#include <string.h>

#include "page.h"

void allocate_page()
{
    FILE* fp = fopen("data/database.db", "ab");

    if (fp == NULL)
    {
        printf("Cannot open database\n");
        return;
    }

    char emptyPage[PAGE_SIZE] = {0};

    fwrite(emptyPage, PAGE_SIZE, 1, fp);

    fclose(fp);

    printf("New page allocated\n");
}

void write_page(int pageNumber, const char* data)
{
    FILE* fp = fopen("data/database.db", "rb+");

    if (fp == NULL)
    {
        printf("Cannot open database\n");
        return;
    }

    fseek(fp, pageNumber * PAGE_SIZE, SEEK_SET);

    fwrite(data, sizeof(char), strlen(data), fp);

    fclose(fp);
}

void read_page(int pageNumber)
{
    FILE* fp = fopen("data/database.db", "rb");

    if (fp == NULL)
    {
        printf("Cannot open database\n");
        return;
    }

    char buffer[PAGE_SIZE];

    fseek(fp, pageNumber * PAGE_SIZE, SEEK_SET);

    fread(buffer, PAGE_SIZE, 1, fp);

    printf("%s\n", buffer);

    fclose(fp);
}

void free_page(int pageNumber)
{
    FILE* fp = fopen("data/database.db", "rb+");

    if (fp == NULL)
    {
        return;
    }

    char emptyPage[PAGE_SIZE] = {0};

    fseek(fp, pageNumber * PAGE_SIZE, SEEK_SET);

    fwrite(emptyPage, PAGE_SIZE, 1, fp);

    fclose(fp);

    printf("Page freed\n");
}