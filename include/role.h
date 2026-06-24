#ifndef ROLE_H
#define ROLE_H

#define MAX_ROLES 20

typedef struct
{
    char username[50];

    char role[50];

    int canSelect;
    int canInsert;
    int canUpdate;
    int canDelete;

} Role;

void create_role(
        const char* username,
        const char* role);

void assign_role(
        const char* username,
        const char* role);

void grant_permission(
        const char* username,
        const char* permission);

void revoke_permission(
        const char* username,
        const char* permission);

void check_permission(
        const char* username);

void show_roles();

#endif