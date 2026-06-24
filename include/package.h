#ifndef PACKAGE_H
#define PACKAGE_H

typedef struct
{
    int id;

    char appName[50];

    char version[20];

    char installDate[20];

} Package;

void install_app(
    int id,
    const char* appName,
    const char* version,
    const char* installDate);

void list_apps();

void find_app(int id);

void remove_app(int id);

#endif