#ifndef SESSION_H
#define SESSION_H

#define MAX_SESSIONS 10

typedef struct
{
    int sessionId;

    char username[50];

    int active;

} Session;

void create_session(
        int sessionId,
        const char* username);

void close_session(int sessionId);

void show_sessions();

#endif