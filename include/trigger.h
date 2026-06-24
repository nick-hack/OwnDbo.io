#ifndef TRIGGER_H
#define TRIGGER_H

typedef struct
{
    char triggerName[50];

    char event[20];

    char tableName[50];

    char action[100];

} Trigger;

void create_trigger(
        const char* triggerName,
        const char* event,
        const char* tableName,
        const char* action);

void execute_trigger(
        const char* event,
        const char* tableName);

void show_triggers();

void drop_trigger(
        const char* triggerName);

#endif