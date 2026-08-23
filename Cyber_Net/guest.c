#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include "aes.h"
#include "guest.h"
#include "manager.h"
#include "user.h"
#include "signup.h"

#define DATA_TEXT_FILE_PATH "data.txt"
#define MAX_LENGTH 30
#define KEY "#Hare1M0r:)abcdz"
#define AES_BLOCK_SIZE 16  // Corrected block size for AES
extern int g_client_socket;


void PrintMyUser(const char* encryptedUserName) {
    char buffer[1024] = {0};

    // Construct the SQL command
    char sql_command[2048] = "select@@@*@@@where@@@username@@@";
    strncat(sql_command, encryptedUserName, sizeof(sql_command) - strlen(sql_command) - 1);

    // Send the SQL command to the server
    write(g_client_socket, sql_command, strlen(sql_command));
    read(g_client_socket, buffer, sizeof(buffer) - 1);

    // Parse and print the result
    printf("\nMy User:\n");

    char *token = strtok(buffer, "\t\n ");
    for(int i = 0 ; i < 5 ; i++){
        if (token != NULL) token = strtok(NULL, "\t\n "); 
    }

    if (token != NULL) printf("    Username: %s\n", token);
    token = strtok(NULL, "\t\n ");
    if (token != NULL) printf("    Password: %s\n", token);
    token = strtok(NULL, "\t\n ");
    if (token != NULL) printf("    Role: %s\n", token);
    token = strtok(NULL, "\t\n ");
    if (token != NULL) printf("    Phone Number: %s\n", token);
    token = strtok(NULL, "\t\n ");
    if (token != NULL) printf("    Email: %s\n", token);

    printf("\n");
}




void DeleteMyUser(const char* encryptedUserName) {
    char buffer[1024] = {0};
    char sql_command[MAX_LENGTH * 3] = "delete@@@";
    strcat(sql_command, encryptedUserName);

    write(g_client_socket, sql_command, strlen(sql_command));
    read(g_client_socket, buffer, 1024);

    if (strlen(buffer) == 0) {
        printf("Error: User not found.\n\n");
        return;
    }
    else
        printf("User has been deleted successfully.\n\n");
    
}

char* addSpacesBeforeCaps(const char* input) {
    if (input == NULL) return NULL;

    // Calculate the length of the new string
    int length = 0;
    const char* temp = input;
    while (*temp) {
        if (isupper(*temp) && temp != input) { // Check for uppercase and not the first character
            length++;
        }
        length++;
        temp++;
    }

    // Allocate space for the new string
    char* result = (char*)malloc(length + 1); // +1 for the null terminator
    if (result == NULL) return NULL; // Check for successful allocation

    const char* src = input;
    char* dst = result;
    while (*src) {
        if (isupper(*src) && src != input) { // Check for uppercase and not the first character
            *dst++ = ' ';
        }
        *dst++ = *src++;
    }
    *dst = '\0'; // Null-terminate the new string

    return result;
}


void ChangePassword(char* encryptedUserName) {
    char newPassword[MAX_LENGTH];
    char passwordVerify[MAX_LENGTH];
    printf("\n    # The Password must include:\n");
    printf("        At least one digit.\n");
    printf("        At least one lowercase letter.\n");
    printf("        At least one uppercase letter.\n");
    printf("        At least one special character.\n");

    printf("    Enter new password: ");
    if (fgets(newPassword, sizeof(newPassword), stdin)) {
        newPassword[strcspn(newPassword, "\n")] = 0; // Remove newline character
        if (strlen(newPassword) >= MAX_LENGTH) {
            printf("Input too long.\n");
            return;
        }
    }
    else {
        printf("Failed to read input.\n");
        return;
    }

    if (!isValidPassword(newPassword, true)) {
        return;
    }

    printf("    Verify new password: ");
    if (fgets(passwordVerify, sizeof(passwordVerify), stdin)) {
        passwordVerify[strcspn(passwordVerify, "\n")] = 0; // Remove newline character
        if (strlen(passwordVerify) >= MAX_LENGTH) {
            printf("Input too long.\n");
            return;
        }
    }
    else {
        printf("Failed to read input.\n");
        return;
    }

    if (strcmp(newPassword, passwordVerify) != 0) {
        printf("    Error: Passwords don't match.\n\n");
        return;
    }

    char encryptedNewPassword[MAX_LENGTH * 2] = { 0 };
    strncpy((char*)encryptedNewPassword, newPassword, MAX_LENGTH - 1);
    Encrypt((unsigned char*)encryptedNewPassword, (unsigned char*)KEY);

    char sql_command[MAX_LENGTH * 5] = "update@@@password@@@";
    strcat(sql_command, encryptedNewPassword);

    strcat(sql_command, "@@@where@@@username@@@");
    strcat(sql_command, encryptedUserName);


    char buffer[1024] = {0};

    write(g_client_socket, sql_command, strlen(sql_command));
    read(g_client_socket, buffer, 1024);

    printf("User details updated successfully.\n");
    // // Find the user by encrypted username
    // for (int i = 0; i < userCount; i++) {
    //     if (strcmp(users[i][0], encryptedUserName) == 0) {
    //         strncpy(users[i][1], (char*)encryptedNewPassword, 1024);
    //         SaveUsersToTextFile(ALL_USERS_TEXT_FILE_PATH, users, userCount);
    //         printf("    Password has been changed successfully.\n\n");
    //         return;
    //     }
    // }

    // printf("    Error: User not found.\n\n");
}



void guestLoggedIn(char* encryptedUserName, char* userName) {
    bool IsPrintedOnce = false;
    
    unsigned char buffer[MAX_LENGTH * 2] = { 0 };
    unsigned char sql_command[120 + 14 + 35 + 1] = { 0 };
    strcpy(sql_command, "select@@@role@@@where@@@username@@@");
    strncat(sql_command, encryptedUserName, MAX_LENGTH * 2);

    // select@@@username@@@password@@@where@@@username@@@HarelMor@@@password@@@Buffer!#4e
    write(g_client_socket, sql_command, strlen(sql_command));
    read(g_client_socket, buffer, MAX_LENGTH * 2);
    
    char *role = strtok(buffer, "\t\n ");
    if (role != NULL) role = strtok(NULL, "\t\n ");
    

    while (true) {
        int choice = 0;

        if (!IsPrintedOnce) {
            printf("\nWelcome %s!\n", addSpacesBeforeCaps(userName));
            printf("You are the %s of the company.\n", role);
            IsPrintedOnce = true;
        }
        else {
            printf("\n%s, ", addSpacesBeforeCaps(userName));
        }

        char input[10];
        char answer = 'n';

        printf("Choose a guest action:\n");
        printf("    1 ~ Print my profile data.\n");
        printf("    2 ~ Change my Password.\n");
        printf("    3 ~ Print company data file.\n");
        printf("    4 ~ Delete my profile.\n");
        printf("    Enter any other key to Log Out.\n");
        printf("    Your Choice: ");

        if (fgets(input, sizeof(input), stdin)) {
            if (sscanf(input, "%d", &choice) != 1) {
                choice = 0; // Default case for invalid input
            }
        }

        switch (choice) {
            
            case 1:
                PrintMyUser(encryptedUserName);
                break;

            case 2:
                ChangePassword(encryptedUserName);
                break;

            case 3:
                DecryptAndPrintFile(DATA_TEXT_FILE_PATH, (unsigned char*)KEY);
                break;

            case 4:
                printf("\nAre you sure you want to delete your account? (y or n)\nEnter: ");
                if (fgets(input, sizeof(input), stdin)) {
                    if (sscanf(input, " %c", &answer) != 1) {
                        answer = 'n'; // Default case for invalid input
                    }
                }

                if (answer == 'y' || answer == 'Y') {
                    DeleteMyUser(encryptedUserName);
                }
                else {
                    printf("The account has not been deleted.\n");
                }
                break;

            default:
                printf("\nYou have logged out of %s,\nBack to the ", addSpacesBeforeCaps(userName));
                return;
        }
    }
}
