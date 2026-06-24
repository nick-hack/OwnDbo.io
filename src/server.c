#include <stdio.h>
#include <winsock2.h>

#include "server.h"

#pragma comment(lib,"ws2_32.lib")

SOCKET serverSocket;

void start_server()
{
    WSADATA wsa;

    WSAStartup(MAKEWORD(2,2), &wsa);

    serverSocket = socket(
                    AF_INET,
                    SOCK_STREAM,
                    0);

    struct sockaddr_in server;

    server.sin_family = AF_INET;

    server.sin_addr.s_addr = INADDR_ANY;

    server.sin_port = htons(9000);

    bind(
        serverSocket,
        (struct sockaddr*)&server,
        sizeof(server));

    listen(serverSocket,5);

    printf("AniketOSDB Server Started\n");

    printf("Listening on port 9000...\n");

    SOCKET clientSocket;

    int c = sizeof(struct sockaddr_in);

    struct sockaddr_in client;

    clientSocket = accept(
                    serverSocket,
                    (struct sockaddr*)&client,
                    &c);

    printf("Client Connected\n");

    char message[200];

    recv(
        clientSocket,
        message,
        sizeof(message),
        0);

    printf("Client Request : %s\n",message);

    closesocket(clientSocket);
}

void stop_server()
{
    closesocket(serverSocket);

    WSACleanup();

    printf("Server Stopped\n");
}