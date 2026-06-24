#include <stdio.h>
#include <string.h>

#include "auth.h"

User users[MAX_USERS];

int userCount = 0;

void register_user(
        int id,
        const char* username,
        const char* password)
{
    users[userCount].id = id;

    strcpy(users[userCount].username, username);

    strcpy(users[userCount].password, password);

    users[userCount].loggedIn = 0;

    userCount++;

    printf("User %s registered\n", username);
}

int login_user(
        const char* username,
        const char* password)
{
    int i;

    for(i = 0; i < userCount; i++)
    {
        if(strcmp(users[i].username, username) == 0 &&
           strcmp(users[i].password, password) == 0)
        {
            users[i].loggedIn = 1;

            printf("%s logged in successfully\n",
                    username);

            return 1;
        }
    }

    printf("Invalid credentials\n");

    return 0;
}

void logout_user(
        const char* username)
{
    int i;

    for(i = 0; i < userCount; i++)
    {
        if(strcmp(users[i].username, username) == 0)
        {
            users[i].loggedIn = 0;

            printf("%s logged out\n",
                    username);

            return;
        }
    }
}

void change_password(
        const char* username,
        const char* newPassword)
{
    int i;

    for(i = 0; i < userCount; i++)
    {
        if(strcmp(users[i].username, username) == 0)
        {
            strcpy(users[i].password,
                   newPassword);

            printf("Password changed for %s\n",
                    username);

            return;
        }
    }
}

void show_users()
{
    int i;

    printf("\n----- USERS -----\n");

    for(i = 0; i < userCount; i++)
    {
        printf("ID       : %d\n",
                users[i].id);

        printf("Username : %s\n",
                users[i].username);

        printf("Status   : %s\n\n",
                users[i].loggedIn ?
                "ONLINE" :
                "OFFLINE");
    }
}