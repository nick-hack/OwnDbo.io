#ifndef CATALOG_H
#define CATALOG_H

typedef struct
{
    char tableName[50];

    char objectType[20];

} CatalogEntry;

void catalog_create_table(
    const char* tableName,
    const char* objectType);

void catalog_list_tables();

void catalog_find_table(const char* tableName);

void catalog_drop_table(const char* tableName);

#endif