#define _CRT_SECURE_NO_WARNINGS
#define MAX_USERS 100

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>
#include "manager.h"
#include "guest.h"
#include "user.h"
#include "signup.h"
#include "main.h"

#define DATA_TEXT_FILE_PATH "data.txt"

int g_client_socket = -1; // Define the global variable

int connect_to_server() {
    struct sockaddr_in servaddr;
    g_client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (g_client_socket == -1) {
        printf("Socket creation failed...\n");
        exit(0);
    }
    printf("Socket successfully created..\n");
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(11100);

    if (connect(g_client_socket, (struct sockaddr*)&servaddr, sizeof(servaddr)) != 0) {
        printf("Connection with the server failed...\n");
        exit(0);
    }
    printf("Connected to the server..\n");
    return 0;
}


bool check_server_connection() {
    char buffer[1];
    int result = recv(g_client_socket, buffer, sizeof(buffer), MSG_PEEK | MSG_DONTWAIT);
    if (result == 0) {
        printf("Server has closed the connection.\n");
        return false;
    }
    if (result < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
        return true;
    }
    if (result < 0) {
        printf("Error checking server connection.\n");
        return false;
    }
    return true;
}



int main() {
    bool IsPrintedOnce = false;
    char input[100];  // Buffer to store the input string
    int choice = 0;

    connect_to_server();

    while (check_server_connection()) {

        if (!IsPrintedOnce) {
            printf("\nWelcome to the company Cyber.Net!\n\n");
            IsPrintedOnce = true;
        }

        printf("Main Menu:\n");
        printf("    1 ~ Log In.\n");
        printf("    2 ~ Sign Up.\n");
        printf("    Enter any other key to close the program.\n");
        printf("    Your Choice: ");

        if (fgets(input, sizeof(input), stdin)) {
            if (sscanf(input, "%d", &choice) != 1) {
                choice = 0; 
            }
        }

        switch (choice) {

            case 1:
                LogIn();
                break;

            case 2:
                SignUp();
                break;

            default:
                printf("\n\nHave a good day!\n");
                close(g_client_socket);
                return 0;
        }
    }

    
    close(g_client_socket);

    printf("Disconnected from server.\n");
    return 0;
}
