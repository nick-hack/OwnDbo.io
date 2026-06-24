#include <stdio.h>
#include <string.h>

#include "catalog.h"

void catalog_create_table(
    const char* tableName,
    const char* objectType)
{
    FILE* fp = fopen("data/catalog.db", "ab");

    if(fp == NULL)
    {
        printf("Cannot open catalog.db\n");
        return;
    }

    CatalogEntry entry;

    strcpy(entry.tableName, tableName);

    strcpy(entry.objectType, objectType);

    fwrite(&entry,sizeof(CatalogEntry),1,fp);

    fclose(fp);

    printf("%s created\n",tableName);
}

void catalog_list_tables()
{
    FILE* fp = fopen("data/catalog.db","rb");

    if(fp == NULL)
    {
        printf("No catalog entries found\n");
        return;
    }

    CatalogEntry entry;

    printf("\n----- SYSTEM CATALOG -----\n");

    while(fread(&entry,sizeof(CatalogEntry),1,fp))
    {
        printf("%-20s %-10s\n",
                entry.tableName,
                entry.objectType);
    }

    fclose(fp);
}

void catalog_find_table(const char* tableName)
{
    FILE* fp = fopen("data/catalog.db","rb");

    if(fp == NULL)
    {
        return;
    }

    CatalogEntry entry;

    while(fread(&entry,sizeof(CatalogEntry),1,fp))
    {
        if(strcmp(entry.tableName,tableName)==0)
        {
            printf("\nFound:\n");

            printf("%s  %s\n",
                   entry.tableName,
                   entry.objectType);

            fclose(fp);

            return;
        }
    }

    printf("\nNot Found\n");

    fclose(fp);
}

void catalog_drop_table(const char* tableName)
{
    FILE* fp = fopen("data/catalog.db","rb");

    FILE* temp = fopen("data/temp.db","wb");

    CatalogEntry entry;

    while(fread(&entry,sizeof(CatalogEntry),1,fp))
    {
        if(strcmp(entry.tableName,tableName)!=0)
        {
            fwrite(&entry,sizeof(CatalogEntry),1,temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("data/catalog.db");

    rename("data/temp.db","data/catalog.db");

    printf("%s dropped\n",tableName);
}