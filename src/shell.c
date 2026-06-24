#include <stdio.h>
#include <string.h>

#include "shell.h"
#include "parser.h"

void show_help()
{
    printf("\nAvailable Commands:\n");

    printf("INSERT <id> <key> <value>\n");

    printf("SELECT <id>\n");

    printf("UPDATE <id> <value>\n");

    printf("DELETE <id>\n");

    printf("HELP\n");

    printf("EXIT\n\n");
}

void execute_command(const char* command)
{
    if(strcmp(command,"HELP")==0)
    {
        show_help();
        return;
    }

    execute_query(command);
}

void start_shell()
{
    char command[256];

    printf("Welcome to AniketOSDB Shell\n");

    printf("Type HELP for commands.\n\n");

    while(1)
    {
        printf("AniketOSDB> ");

        fgets(command,sizeof(command),stdin);

        command[strcspn(command,"\n")] = '\0';

        if(strcmp(command,"EXIT")==0)
        {
            printf("Goodbye.\n");

            break;
        }

        execute_command(command);
    }
}