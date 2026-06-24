#include <stdio.h>
#include <string.h>

#include "parser.h"
#include "executor.h"

void execute_query(const char* query)
{
    int id;
    char key[50];
    char value[100];

    if(strncmp(query,"INSERT INTO USERS VALUES(",25)==0)
    {
        if(sscanf(query,
                  "INSERT INTO USERS VALUES(%d,'%49[^']','%99[^']')",
                  &id,
                  key,
                  value)==3)
        {
            execute_insert(id,key,value);
        }
        else
        {
            printf("Invalid INSERT syntax\n");
        }
    }
    else if(strncmp(query,"SELECT",6)==0)
    {
        execute_select(0);
    }
    else if(strncmp(query,"UPDATE USERS SET VALUE=",23)==0)
    {
        if(sscanf(query,
                  "UPDATE USERS SET VALUE='%99[^']' WHERE ID=%d",
                  value,
                  &id)==2)
        {
            execute_update(id,value);
        }
        else
        {
            printf("Invalid UPDATE syntax\n");
        }
    }
    else if(strncmp(query,"DELETE FROM USERS WHERE ID=",27)==0)
    {
        if(sscanf(query,
                  "DELETE FROM USERS WHERE ID=%d",
                  &id)==1)
        {
            execute_delete(id);
        }
        else
        {
            printf("Invalid DELETE syntax\n");
        }
    }
    else
    {
        printf("Unknown SQL command\n");
    }
}