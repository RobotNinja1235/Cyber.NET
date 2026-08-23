#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include "aes.h"
#include "user.h"
#include "signup.h"
#include "guest.h"
#include "manager.h"

#define DATA_TEXT_FILE_PATH "data.txt"

#define MAX_LENGTH 30
#define KEY "#Hare1M0r:)abcdz"

#define AES_BLOCK_SIZE 16  

extern int g_client_socket;

void DecryptAndPrintFile(const char* filePath, unsigned char* key) {
    // Open the encrypted file for reading
    FILE* file = fopen(filePath, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Read encrypted data from the file
    unsigned char ciphertext[1024]; // Adjust size as necessary
    if (fgets((char*)ciphertext, sizeof(ciphertext), file) == NULL) {
        fprintf(stderr, "Failed to read data from file\n");
        fclose(file);
        return;
    }
    fclose(file);

    // Remove the newline character if present
    size_t len = strlen((char*)ciphertext);
    if (ciphertext[len - 1] == '\n') {
        ciphertext[len - 1] = '\0';
    }

    // Decrypt the data
    Decrypt(ciphertext, key);

    // Print the decrypted data
    printf("\nCompany Data:\n%s\n\n", ciphertext);
}

void WriteInDataFile(const char* dataToWrite) {
    FILE* file = fopen(DATA_TEXT_FILE_PATH, "w");  // Open the file in write mode
    if (file == NULL) {
        perror("Error opening file"); // Print an error message if the file couldn't be opened
        return;
    }

    // Write the string data to the file with a newline at the end
    fprintf(file, "%s\n", dataToWrite);

    // Close the file
    fclose(file);

    // Print confirmation message
    printf("\nData written to the file successfully.\n");
}

void extract_substring(char *source, char *dest, int start, int end) {
    int length = end - start;
    if (length <= 0) {
        dest[0] = '\0';  // Empty string
        return;
    }
    strncpy(dest, source + start, length);
    dest[length] = '\0';  // Null-terminate the destination string
}

void PrintAllUsers() {
    char sql_command1[] = {"select@@@count(*)"};
    char buffer1[1024] = {0};
    char countUsers[1024] = {0};

    write(g_client_socket, sql_command1, strlen(sql_command1));
    read(g_client_socket, buffer1, 1024);
    extract_substring(buffer1,countUsers, 9, strlen(buffer1)-1);
    printf("\nThere are %s users in the system:\n", countUsers);

    char sql_command[] = {"select@@@*"};
    char buffer[1024] = {0};
    // printf("\nThe query: ");
    // fputs(sql_command, stdout);
    printf("\n");

    write(g_client_socket, sql_command, strlen(sql_command));
    read(g_client_socket, buffer, 1024);
    
    fputs(buffer, stdout);
    printf("\n");


}


void UpdatePersonalDetailsOfUsers() {
    PrintAllUsers();

    bool isUserFound = false;
    char targetUserName[MAX_LENGTH*2] = {0};
    char encryptedUserName[MAX_LENGTH*2] = {0};
    char buffer[1024] = {0};

    printf("Enter the UserName you want to change: ");
    if (fgets(targetUserName, sizeof(targetUserName), stdin)) {
        targetUserName[strcspn(targetUserName, "\n")] = 0; // Remove newline character
        if (strlen(targetUserName) >= MAX_LENGTH*2) {
            printf("Input too long.\n");
            return;
        }
    } else {
        printf("Failed to read input.\n");
        return;
    }

    Encrypt((unsigned char*)targetUserName, (unsigned char*)KEY);  // Encrypt user input for matching
    strncpy(encryptedUserName, targetUserName, MAX_LENGTH*2);

    char sql_command1[MAX_LENGTH * 2] = "select@@@*@@@where@@@username@@@";
    strncat(sql_command1, encryptedUserName, MAX_LENGTH*2);
    write(g_client_socket, sql_command1, strlen(sql_command1));
    read(g_client_socket, buffer, 1024);

    if (strlen(buffer) == 0) {
        printf("Error: User not found.\n\n");
        return;
    }

    char decryptedUserName[1024];
    char decryptedPassword[1024];
    char decryptedRole[1024];
    char decryptedPhoneNumber[1024];
    char decryptedEmail[1024];

    
    // Tokenize the buffer to extract the values
    char *token = strtok(buffer, "\t\n ");
    for(int i = 0 ; i < 5 ; i++){
        if (token != NULL) token = strtok(NULL, "\t\n "); 

    }

    if (token != NULL) strcpy(decryptedUserName, token);
    if (token != NULL) token = strtok(NULL, "\t\n "); 
    if (token != NULL) strcpy(decryptedPassword, token);
    if (token != NULL) token = strtok(NULL, "\t\n "); 
    if (token != NULL) strcpy(decryptedRole, token);
    if (token != NULL) token = strtok(NULL, "\t\n "); 
    if (token != NULL) strcpy(decryptedPhoneNumber, token);
    if (token != NULL) token = strtok(NULL, "\t\n "); 
    if (token != NULL) strcpy(decryptedEmail, token);

    while (true) {
        printf("\nChoose the attribute you want to update:\n");
        printf("    1 ~ User Name: %s\n", decryptedUserName);
        printf("    2 ~ Password: %s\n", decryptedPassword);
        printf("    3 ~ Role: %s\n", decryptedRole);
        printf("    4 ~ Phone Number: %s\n", decryptedPhoneNumber);
        printf("    5 ~ Email: %s\n", decryptedEmail);
        printf("    Enter any other NUMBER to Exit.\n");
        printf("    Your choice: ");

        char choiceInput[10];
        int attributeChoice = 0;
        if (fgets(choiceInput, sizeof(choiceInput), stdin)) {
            if (sscanf(choiceInput, "%d", &attributeChoice) != 1) {
                printf("Invalid choice. Please enter a number.\n");
                continue;
            }
        } else {
            printf("Failed to read input.\n");
            continue;
        }

        if (!(attributeChoice >= 1 && attributeChoice <= 5)) {
            break;  // Exit the loop on invalid choice
        }

        char newAttributeValue[MAX_LENGTH] = {0};
        printf("Enter the new value: ");
        if (fgets(newAttributeValue, sizeof(newAttributeValue), stdin)) {
            newAttributeValue[strcspn(newAttributeValue, "\n")] = 0; // Remove newline character
        } else {
            printf("Failed to read input.\n");
            continue;
        }

        // Apply changes based on the user choice
        switch (attributeChoice) {
            case 1:
                if (isValidUsername(newAttributeValue)) {
                    strcpy(decryptedUserName, newAttributeValue);
                } else {
                    printf("Error: Invalid username format.\n");
                }
                break;

            case 2:
                if (isValidPassword(newAttributeValue, true)) {
                    strcpy(decryptedPassword, newAttributeValue);
                } else {
                    printf("Error: Invalid password format.\n");
                }
                break;

            case 3:
                if (isValidRole(newAttributeValue)) {
                    strcpy(decryptedRole, newAttributeValue);
                } else {
                    printf("Error: Invalid role format.\n");
                }
                break;

            case 4:
                if (isValidPhoneNumber(newAttributeValue)) {
                    strcpy(decryptedPhoneNumber, newAttributeValue);
                } else {
                    printf("Error: Invalid phone number format.\n");
                }
                break;

            case 5:
                if (isValidEmail(newAttributeValue)) {
                    for (int j = 0; newAttributeValue[j]; j++) {
                        newAttributeValue[j] = tolower(newAttributeValue[j]);
                    }
                    strcpy(decryptedEmail, newAttributeValue);
                } else {
                    printf("Error: Invalid email format.\n\n");
                }
                break;
        }
    }

    Encrypt((unsigned char*)decryptedUserName, (unsigned char*)KEY);
    Encrypt((unsigned char*)decryptedPassword, (unsigned char*)KEY);
    Encrypt((unsigned char*)decryptedRole, (unsigned char*)KEY);
    Encrypt((unsigned char*)decryptedPhoneNumber, (unsigned char*)KEY);
    Encrypt((unsigned char*)decryptedEmail, (unsigned char*)KEY);

    // Re-encrypt and update the user details
    char sql_command2[MAX_LENGTH * 5] = "update@@@username@@@";
    strcat(sql_command2, decryptedUserName);
    strcat(sql_command2, "@@@password@@@");
    strcat(sql_command2, decryptedPassword);
    strcat(sql_command2, "@@@role@@@");
    strcat(sql_command2, decryptedRole);
    strcat(sql_command2, "@@@phone_number@@@");
    strcat(sql_command2, decryptedPhoneNumber);
    strcat(sql_command2, "@@@email@@@");
    strcat(sql_command2, decryptedEmail);
    strcat(sql_command2, "@@@where@@@username@@@");
    strcat(sql_command2, encryptedUserName);

    write(g_client_socket, sql_command2, strlen(sql_command2));
    read(g_client_socket, buffer, 1024);

    printf("User details updated successfully.\n");
}

void DeleteDataFile() {
    int result = remove(DATA_TEXT_FILE_PATH);

    // Check if the file was deleted successfully
    if (result == 0) {
        printf("File '%s' has been deleted successfully.\n\n", DATA_TEXT_FILE_PATH);
    }
    else {
        perror("Error deleting file\n\n");
    }
}

void DeleteUserByUsername() {
    PrintAllUsers();
    char userName[MAX_LENGTH];
    char buffer[1024] = {0};
    
    printf("Enter the username of the user you want to delete: ");

    if (fgets(userName, sizeof(userName), stdin)) {
        size_t len = strcspn(userName, "\n");
        if (len == MAX_LENGTH - 1 && userName[len] != '\n') {
            // Input was too long, discard the rest of the line
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Error: Input too long.\n\n");
            return;
        }
        userName[len] = 0; // Remove newline character
    }

    char encryptedUserName[MAX_LENGTH * 2] = { 0 };
    strncpy((char*)encryptedUserName, userName, MAX_LENGTH - 1);
    Encrypt((unsigned char*)encryptedUserName, (unsigned char*)KEY);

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

void managerLoggedIn(char* userName) {
    unsigned char input[MAX_LENGTH];
    bool IsPrintedOnce = false;
    int choice = 0;

    while (true) {
        if (!IsPrintedOnce) {
            printf("\nWelcome The Manager %s!\n", addSpacesBeforeCaps(userName));
            IsPrintedOnce = true;
        }

        printf("The Manager Menu,\n");
        printf("Choose an action:\n");
        printf("    1 ~ Print all users in the system.\n");
        printf("    2 ~ Changing a user's personal details.\n");
        printf("    3 ~ Select a user to delete.\n");
        printf("    4 ~ Print company data file.\n");
        printf("    5 ~ Write in the company data file.\n");
        printf("    6 ~ Delete the company data file.\n");
        printf("    Enter any other key to Log Out.\n");
        printf("    Your Choice: ");

        if (fgets(input, sizeof(input), stdin)) {
            if (sscanf(input, "%d", &choice) != 1) {
                choice = 0; // אם לא מצליחים לפענח את הקלט למספר שלם, מגדירים את הבחירה ל-0
            }
        }

        switch (choice) {

            case 1:
                PrintAllUsers();
                break;

            case 2:
                UpdatePersonalDetailsOfUsers();
                break;

            case 3:
                DeleteUserByUsername();
                break;

            case 4:
                DecryptAndPrintFile(DATA_TEXT_FILE_PATH, (unsigned char*)KEY);
                break;

            case 5: 
                printf("\nEnter your text to save in the file: ");
                if (fgets((char*)input, sizeof(input), stdin)) {
                    input[strcspn((char*)input, "\n")] = 0;
                    Encrypt(input, (unsigned char*)KEY);
                    WriteInDataFile((char*)input);
                }
                break;

            case 6:
                DeleteDataFile();
                break;

            default:
                break;
        }

        if (!(choice >= 1 && choice <= 6)) {
            printf("\nYou have logged out of %s,\nBack to the ", addSpacesBeforeCaps(userName));
            break;
        }
    }
}
