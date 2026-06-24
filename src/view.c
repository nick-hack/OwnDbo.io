#include <stdio.h>
#include <string.h>

#include "view.h"

void create_view(
    const char* viewName,
    const char* query)
{
    FILE* fp = fopen("data/views.db","ab");

    if(fp == NULL)
    {
        printf("Cannot open views.db\n");
        return;
    }

    View view;

    strcpy(view.viewName,viewName);

    strcpy(view.query,query);

    fwrite(&view,sizeof(View),1,fp);

    fclose(fp);

    printf("View %s created\n",
           viewName);
}

void show_views()
{
    FILE* fp = fopen("data/views.db","rb");

    if(fp == NULL)
    {
        printf("No views found\n");

        return;
    }

    View view;

    printf("\n----- VIEWS -----\n\n");

    while(fread(&view,sizeof(View),1,fp))
    {
        printf("View : %s\n",
               view.viewName);

        printf("Query: %s\n\n",
               view.query);
    }

    fclose(fp);
}

void execute_view(
    const char* viewName)
{
    FILE* fp = fopen("data/views.db","rb");

    if(fp == NULL)
    {
        printf("No views found\n");

        return;
    }

    View view;

    while(fread(&view,sizeof(View),1,fp))
    {
        if(strcmp(view.viewName,viewName)==0)
        {
            printf("\nExecuting View\n");

            printf("View  : %s\n",
                   view.viewName);

            printf("Query : %s\n",
                   view.query);

            fclose(fp);

            return;
        }
    }

    printf("View not found\n");

    fclose(fp);
}

void drop_view(
    const char* viewName)
{
    FILE* fp = fopen("data/views.db","rb");

    FILE* temp = fopen("data/temp.db","wb");

    View view;

    while(fread(&view,sizeof(View),1,fp))
    {
        if(strcmp(view.viewName,viewName)!=0)
        {
            fwrite(&view,sizeof(View),1,temp);
        }
    }

    fclose(fp);

    fclose(temp);

    remove("data/views.db");

    rename("data/temp.db",
           "data/views.db");

    printf("View %s dropped\n",
           viewName);
}