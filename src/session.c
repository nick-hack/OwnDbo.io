#include <stdio.h>
#include <string.h>

#include "session.h"

Session sessions[MAX_SESSIONS];

void create_session(
        int sessionId,
        const char* username)
{
    int i;

    for(i=0;i<MAX_SESSIONS;i++)
    {
        if(sessions[i].active == 0)
        {
            sessions[i].sessionId = sessionId;

            strcpy(
                sessions[i].username,
                username);

            sessions[i].active = 1;

            printf(
                "Session %d created for %s\n",
                sessionId,
                username);

            return;
        }
    }

    printf("Maximum sessions reached\n");
}

void close_session(int sessionId)
{
    int i;

    for(i=0;i<MAX_SESSIONS;i++)
    {
        if(
            sessions[i].active &&
            sessions[i].sessionId == sessionId)
        {
            sessions[i].active = 0;

            printf(
                "Session %d closed\n",
                sessionId);

            return;
        }
    }

    printf("Session not found\n");
}

void show_sessions()
{
    int i;

    printf("\n----- ACTIVE SESSIONS -----\n");

    for(i=0;i<MAX_SESSIONS;i++)
    {
        if(sessions[i].active)
        {
            printf(
                "Session ID : %d\n",
                sessions[i].sessionId);

            printf(
                "Username   : %s\n\n",
                sessions[i].username);
        }
    }
}