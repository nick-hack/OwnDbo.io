#include <stdio.h>
#include <string.h>

#include "role.h"

Role roles[MAX_ROLES];

int roleCount = 0;

void create_role(
        const char* username,
        const char* role)
{
    strcpy(roles[roleCount].username, username);

    strcpy(roles[roleCount].role, role);

    roles[roleCount].canSelect = 0;
    roles[roleCount].canInsert = 0;
    roles[roleCount].canUpdate = 0;
    roles[roleCount].canDelete = 0;

    roleCount++;

    printf("Role %s created for %s\n",
            role,
            username);
}

void assign_role(
        const char* username,
        const char* role)
{
    int i;

    for(i=0;i<roleCount;i++)
    {
        if(strcmp(roles[i].username,username)==0)
        {
            strcpy(roles[i].role,role);

            printf("%s assigned to %s role\n",
                    username,
                    role);

            return;
        }
    }
}

void grant_permission(
        const char* username,
        const char* permission)
{
    int i;

    for(i=0;i<roleCount;i++)
    {
        if(strcmp(roles[i].username,username)==0)
        {
            if(strcmp(permission,"SELECT")==0)
                roles[i].canSelect=1;

            if(strcmp(permission,"INSERT")==0)
                roles[i].canInsert=1;

            if(strcmp(permission,"UPDATE")==0)
                roles[i].canUpdate=1;

            if(strcmp(permission,"DELETE")==0)
                roles[i].canDelete=1;
        }
    }
}

void revoke_permission(
        const char* username,
        const char* permission)
{
    int i;

    for(i=0;i<roleCount;i++)
    {
        if(strcmp(roles[i].username,username)==0)
        {
            if(strcmp(permission,"SELECT")==0)
                roles[i].canSelect=0;

            if(strcmp(permission,"INSERT")==0)
                roles[i].canInsert=0;

            if(strcmp(permission,"UPDATE")==0)
                roles[i].canUpdate=0;

            if(strcmp(permission,"DELETE")==0)
                roles[i].canDelete=0;
        }
    }
}

void check_permission(
        const char* username)
{
    int i;

    for(i=0;i<roleCount;i++)
    {
        if(strcmp(roles[i].username,username)==0)
        {
            printf("\nUser : %s\n",username);

            printf("Role : %s\n",roles[i].role);

            printf("SELECT : %s\n",
                   roles[i].canSelect ? "YES":"NO");

            printf("INSERT : %s\n",
                   roles[i].canInsert ? "YES":"NO");

            printf("UPDATE : %s\n",
                   roles[i].canUpdate ? "YES":"NO");

            printf("DELETE : %s\n",
                   roles[i].canDelete ? "YES":"NO");

            return;
        }
    }
}

void show_roles()
{
    int i;

    printf("\n----- ROLES -----\n");

    for(i=0;i<roleCount;i++)
    {
        printf("%s -> %s\n",
                roles[i].username,
                roles[i].role);
    }
}