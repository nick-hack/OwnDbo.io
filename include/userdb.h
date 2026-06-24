#ifndef USERDB_H
#define USERDB_H

typedef struct
{
    int id;
    char username[50];
    char password[50];

} User;

void create_user(int id, const char* username, const char* password);

void list_users();

void find_user(int id);

void delete_user(int id);

#endif