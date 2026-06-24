#ifndef VIEW_H
#define VIEW_H

typedef struct
{
    char viewName[50];
    char query[256];

} View;

void create_view(
    const char* viewName,
    const char* query);

void drop_view(
    const char* viewName);

void show_views();

void execute_view(
    const char* viewName);

#endif