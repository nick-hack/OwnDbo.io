#include <stdio.h>
#include <string.h>

#include "package.h"

void install_app(
    int id,
    const char* appName,
    const char* version,
    const char* installDate)
{
    FILE* fp = fopen("data/packages.db", "ab");

    if (fp == NULL)
    {
        printf("Cannot open packages.db\n");
        return;
    }

    Package package;

    package.id = id;

    strcpy(package.appName, appName);

    strcpy(package.version, version);

    strcpy(package.installDate, installDate);

    fwrite(&package, sizeof(Package), 1, fp);

    fclose(fp);
}

void list_apps()
{
    FILE* fp = fopen("data/packages.db", "rb");

    if (fp == NULL)
    {
        printf("No packages found\n");
        return;
    }

    Package package;

    while (fread(&package, sizeof(Package), 1, fp))
    {
        printf("\nID           : %d\n", package.id);

        printf("Application  : %s\n", package.appName);

        printf("Version      : %s\n", package.version);

        printf("Install Date : %s\n", package.installDate);
    }

    fclose(fp);
}

void find_app(int id)
{
    FILE* fp = fopen("data/packages.db", "rb");

    if (fp == NULL)
    {
        return;
    }

    Package package;

    while (fread(&package, sizeof(Package), 1, fp))
    {
        if (package.id == id)
        {
            printf("\nPackage Found\n");

            printf("ID           : %d\n", package.id);

            printf("Application  : %s\n", package.appName);

            printf("Version      : %s\n", package.version);

            printf("Install Date : %s\n", package.installDate);

            fclose(fp);

            return;
        }
    }

    printf("\nPackage not found\n");

    fclose(fp);
}

void remove_app(int id)
{
    FILE* fp = fopen("data/packages.db", "rb");

    FILE* temp = fopen("data/temp.db", "wb");

    Package package;

    while (fread(&package, sizeof(Package), 1, fp))
    {
        if (package.id != id)
        {
            fwrite(&package, sizeof(Package), 1, temp);
        }
    }

    fclose(fp);

    fclose(temp);

    remove("data/packages.db");

    rename("data/temp.db", "data/packages.db");
}