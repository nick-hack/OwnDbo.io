#include <stdio.h>
#include <string.h>

#include "userdb.h"

void create_user(int id, const char* username, const char* password)
{
    FILE* fp = fopen("data/users.db", "ab");

    if (fp == NULL)
    {
        printf("Cannot open users.db\n");
        return;
    }

    User user;

    user.id = id;

    strcpy(user.username, username);

    strcpy(user.password, password);

    fwrite(&user, sizeof(User), 1, fp);

    fclose(fp);
}

void list_users()
{
    FILE* fp = fopen("data/users.db", "rb");

    if (fp == NULL)
    {
        printf("No users found\n");
        return;
    }

    User user;

    while (fread(&user, sizeof(User), 1, fp))
    {
        printf("\nID       : %d\n", user.id);
        printf("Username : %s\n", user.username);
        printf("Password : %s\n", user.password);
    }

    fclose(fp);
}

void find_user(int id)
{
    FILE* fp = fopen("data/users.db", "rb");

    if (fp == NULL)
    {
        return;
    }

    User user;

    while (fread(&user, sizeof(User), 1, fp))
    {
        if (user.id == id)
        {
            printf("\nUser Found\n");

            printf("ID       : %d\n", user.id);
            printf("Username : %s\n", user.username);
            printf("Password : %s\n", user.password);

            fclose(fp);

            return;
        }
    }

    printf("\nUser not found\n");

    fclose(fp);
}

void delete_user(int id)
{
    FILE* fp = fopen("data/users.db", "rb");

    FILE* temp = fopen("data/temp.db", "wb");

    User user;

    while (fread(&user, sizeof(User), 1, fp))
    {
        if (user.id != id)
        {
            fwrite(&user, sizeof(User), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("data/users.db");

    rename("data/temp.db", "data/users.db");
}