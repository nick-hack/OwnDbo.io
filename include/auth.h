#ifndef AUTH_H
#define AUTH_H

#define MAX_USERS 100

typedef struct
{
    int id;

    char username[50];

    char password[50];

    int loggedIn;

} User;

void register_user(
        int id,
        const char* username,
        const char* password);

int login_user(
        const char* username,
        const char* password);

void logout_user(
        const char* username);

void change_password(
        const char* username,
        const char* newPassword);

void show_users();

#endif