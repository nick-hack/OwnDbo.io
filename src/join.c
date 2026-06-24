#include <stdio.h>

#include "join.h"

typedef struct
{
    int id;
    char name[50];

} User;

typedef struct
{
    int orderId;
    int userId;
    char product[50];

} Order;

void inner_join()
{
    FILE* userFile = fopen("data/users.db","rb");

    FILE* orderFile = fopen("data/orders.db","rb");

    if(userFile == NULL || orderFile == NULL)
    {
        printf("Table files not found\n");

        return;
    }

    User user;

    Order order;

    printf("\n----- INNER JOIN -----\n\n");

    while(fread(&user,sizeof(User),1,userFile))
    {
        rewind(orderFile);

        while(fread(&order,sizeof(Order),1,orderFile))
        {
            if(user.id == order.userId)
            {
                printf(
                    "%d %s -> Order %d (%s)\n",
                    user.id,
                    user.name,
                    order.orderId,
                    order.product);
            }
        }
    }

    fclose(userFile);

    fclose(orderFile);
}

void left_join()
{
    FILE* userFile = fopen("data/users.db","rb");

    FILE* orderFile = fopen("data/orders.db","rb");

    if(userFile == NULL || orderFile == NULL)
    {
        printf("Table files not found\n");

        return;
    }

    User user;

    Order order;

    printf("\n----- LEFT JOIN -----\n\n");

    while(fread(&user,sizeof(User),1,userFile))
    {
        int found = 0;

        rewind(orderFile);

        while(fread(&order,sizeof(Order),1,orderFile))
        {
            if(user.id == order.userId)
            {
                found = 1;

                printf(
                    "%d %s -> %s\n",
                    user.id,
                    user.name,
                    order.product);
            }
        }

        if(!found)
        {
            printf(
                "%d %s -> NULL\n",
                user.id,
                user.name);
        }
    }

    fclose(userFile);

    fclose(orderFile);
}

void cross_join()
{
    FILE* userFile = fopen("data/users.db","rb");

    FILE* orderFile = fopen("data/orders.db","rb");

    if(userFile == NULL || orderFile == NULL)
    {
        printf("Table files not found\n");

        return;
    }

    User user;

    Order order;

    printf("\n----- CROSS JOIN -----\n\n");

    while(fread(&user,sizeof(User),1,userFile))
    {
        rewind(orderFile);

        while(fread(&order,sizeof(Order),1,orderFile))
        {
            printf(
                "%s x %s\n",
                user.name,
                order.product);
        }
    }

    fclose(userFile);

    fclose(orderFile);
}