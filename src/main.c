#include <stdio.h>
#include <string.h>

#include "parser.h"

int main()
{
    char query[1000];

    printf("====================================\n");
    printf("        Welcome to AniketOSDB\n");
    printf("====================================\n");

    printf("\nType HELP for commands.");
    printf("\nType EXIT to quit.\n");

    while (1)
    {
        printf("\nAniketOSDB> ");

        if (fgets(query, sizeof(query), stdin) == NULL)
        {
            break;
        }

        /* Remove newline */
        query[strcspn(query, "\n")] = '\0';

        /* Ignore empty input */
        if (strlen(query) == 0)
        {
            continue;
        }

        /* Exit */
        if (strcmp(query, "EXIT") == 0 ||
            strcmp(query, "exit") == 0)
        {
            printf("\nShutting down AniketOSDB...\n");
            break;
        }

        /* Help */
        if (strcmp(query, "HELP") == 0 ||
            strcmp(query, "help") == 0)
        {
            printf("\n========== Supported Commands ==========\n");

            printf("\nINSERT INTO USERS VALUES(1,'ANIKET','ADMIN')");

            printf("\nSELECT * FROM USERS");

            printf("\nUPDATE USERS SET VALUE='CEO' WHERE ID=1");

            printf("\nDELETE FROM USERS WHERE ID=1");

            printf("\nBEGIN");

            printf("\nCOMMIT");

            printf("\nROLLBACK");

            printf("\nSHOW TABLES");

            printf("\nHELP");

            printf("\nEXIT");

            printf("\n========================================\n");

            continue;
        }

        /* Show Tables */
        if (strcmp(query, "SHOW TABLES") == 0)
        {
            printf("\nUSERS");
            printf("\nORDERS");
            printf("\nPRODUCTS");
            printf("\n");

            continue;
        }

        /* Transaction Commands */
        if (strcmp(query, "BEGIN") == 0)
        {
            printf("Transaction started.\n");
            continue;
        }

        if (strcmp(query, "COMMIT") == 0)
        {
            printf("Transaction committed.\n");
            continue;
        }

        if (strcmp(query, "ROLLBACK") == 0)
        {
            printf("Transaction rolled back.\n");
            continue;
        }

        /* Pass SQL to Parser */
        execute_query(query);
    }

    printf("\nGoodbye from AniketOSDB\n");

    return 0;
}