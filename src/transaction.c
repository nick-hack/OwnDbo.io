#include <stdio.h>

#include "transaction.h"

int transactionActive = 0;

void begin_transaction()
{
    if(transactionActive)
    {
        printf("Transaction already active\n");
        return;
    }

    transactionActive = 1;

    FILE* fp = fopen("logs/transaction.log","a");

    fprintf(fp,"BEGIN TRANSACTION\n");

    fclose(fp);

    printf("Transaction Started\n");
}

void commit_transaction()
{
    if(!transactionActive)
    {
        printf("No active transaction\n");
        return;
    }

    FILE* fp = fopen("logs/transaction.log","a");

    fprintf(fp,"COMMIT\n");

    fclose(fp);

    transactionActive = 0;

    printf("Transaction Committed\n");
}

void rollback_transaction()
{
    if(!transactionActive)
    {
        printf("No active transaction\n");
        return;
    }

    FILE* fp = fopen("logs/transaction.log","a");

    fprintf(fp,"ROLLBACK\n");

    fclose(fp);

    transactionActive = 0;

    printf("Transaction Rolled Back\n");
}