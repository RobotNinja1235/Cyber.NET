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
#include "guest.h"
#include "signup.h"
#include "manager.h"

#define DATA_TEXT_FILE_PATH "data.txt"

#define MAX_LENGTH 30
#define KEY "#Hare1M0r:)abcdz"

#define AES_BLOCK_SIZE 16  // Corrected block size for AES
#define MAX_USERS 100

extern int g_client_socket;

void Encrypt(unsigned char* plaintext, unsigned char* key) {
    int expandedKeySize = 176;
    unsigned char expandedKey[176];

    size_t plaintextLength = strlen((const char*)plaintext);
    size_t paddedLength = plaintextLength + (AES_BLOCK_SIZE - (plaintextLength % AES_BLOCK_SIZE)); // paddedLength = 16 or 32 or ...
    unsigned char ciphertextBuffer[1024];  // Ensure this buffer is large enough for your expected data.

    if (sizeof(ciphertextBuffer) < paddedLength) {
        fprintf(stderr, "Buffer too small for padded plaintext.\n");
        return;
    }

    unsigned char* paddedPlaintext = malloc(paddedLength);
    if (!paddedPlaintext) {
        fprintf(stderr, "Memory allocation failed\n");
        return;  // Check if malloc failed
    }
    memcpy(paddedPlaintext, plaintext, plaintextLength);

    // Apply PKCS7 padding
    unsigned char padValue = AES_BLOCK_SIZE - (plaintextLength % AES_BLOCK_SIZE);
    memset(paddedPlaintext + plaintextLength, padValue, padValue);

    // Expand the key
    expandKey(expandedKey, key, 16, expandedKeySize);

    // Encrypt each block
    for (size_t i = 0; i < paddedLength / AES_BLOCK_SIZE; i++) {
        aes_encrypt(paddedPlaintext + i * AES_BLOCK_SIZE, ciphertextBuffer + i * AES_BLOCK_SIZE, expandedKey, 16);
    }
    memcpy(plaintext, ciphertextBuffer, paddedLength);
    plaintext[paddedLength] = '\0';  // Add null-terminator

    free(paddedPlaintext);
}

void Decrypt(unsigned char* ciphertext, unsigned char* key) {
    int expandedKeySize = 176;
    unsigned char expandedKey[176];

    size_t ciphertextLength = strlen((const char*)ciphertext);
    unsigned char plaintextBuffer[1024];  // Ensure this buffer is large enough for your expected data.

    if (sizeof(plaintextBuffer) < ciphertextLength) {
        fprintf(stderr, "Buffer too small for decrypted data.\n");
        return;
    }

    // Expand the key
    expandKey(expandedKey, key, 16, expandedKeySize);

    // Decrypt each block
    for (size_t i = 0; i < ciphertextLength / AES_BLOCK_SIZE; i++) {
        aes_decrypt(ciphertext + i * AES_BLOCK_SIZE, plaintextBuffer + i * AES_BLOCK_SIZE, expandedKey, 16);
    }

    // Remove PKCS7 padding
    unsigned char lastByte = plaintextBuffer[ciphertextLength - 1];
    if (lastByte > 0 && lastByte <= AES_BLOCK_SIZE) {  // Validate padding
        size_t realLength = ciphertextLength - lastByte;
        memcpy(ciphertext, plaintextBuffer, realLength);
        ciphertext[realLength] = '\0'; // Ensure null-termination
    }
    else {
        return;
    }
}




char* get_password() {
    char input[20];
    char* password = NULL;
    printf("    Enter your password: ");
    gets(input);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character
    password = (char*)malloc(strlen(input) * sizeof(char));

    strcpy(password, input);

    return password;
}


void create_user(const char* userName, const char* password, const char* role, const char* phoneNumber, const char* email) {
    // Encrypting and adding each field
    unsigned char encryptedUserName[MAX_LENGTH * 2] = { 0 };
    unsigned char encryptedPasswordFromDataBase[MAX_LENGTH * 2] = { 0 };
    unsigned char encryptedRole[MAX_LENGTH * 2] = { 0 };
    unsigned char encryptedPhoneNumber[MAX_LENGTH * 2] = { 0 };
    unsigned char encryptedEmail[MAX_LENGTH * 2] = { 0 };
    unsigned char sql_command[300 + 6 + 15] = { 0 };

    strncpy((char*)encryptedUserName, userName, MAX_LENGTH - 1);
    Encrypt(encryptedUserName, (unsigned char*)KEY);

    strncpy((char*)encryptedPasswordFromDataBase, password, MAX_LENGTH - 1);
    Encrypt(encryptedPasswordFromDataBase, (unsigned char*)KEY);

    strncpy((char*)encryptedRole, role, MAX_LENGTH - 1);
    Encrypt(encryptedRole, (unsigned char*)KEY);

    strncpy((char*)encryptedPhoneNumber, phoneNumber, MAX_LENGTH - 1);
    Encrypt(encryptedPhoneNumber, (unsigned char*)KEY);

    strncpy((char*)encryptedEmail, email, MAX_LENGTH - 1);
    Encrypt(encryptedEmail, (unsigned char*)KEY);

    strcpy(sql_command, "insert@@@");
    strncat(sql_command, encryptedUserName, MAX_LENGTH * 2);
    strcat(sql_command, "@@@");
    strncat(sql_command, encryptedPasswordFromDataBase, MAX_LENGTH * 2);
    strcat(sql_command, "@@@");
    strncat(sql_command, encryptedRole, MAX_LENGTH * 2);
    strcat(sql_command, "@@@");
    strncat(sql_command, encryptedPhoneNumber, MAX_LENGTH * 2);
    strcat(sql_command, "@@@");
    strncat(sql_command, encryptedEmail, MAX_LENGTH * 2);

    write(g_client_socket, sql_command, strlen(sql_command));

    printf("The user was successfully created in the system.\n");
}

void LogIn() {
    char inputUserName[MAX_LENGTH];
    char* inputPassword;
    //g_client_socket = client_socket;
    printf("\nLog In:\n");
    printf("    Enter your username: ");
    if (fgets(inputUserName, sizeof(inputUserName), stdin)) {
        inputUserName[strcspn(inputUserName, "\n")] = '\0'; // Remove newline character
    }

    unsigned char encryptedInputUserName[MAX_LENGTH * 2] = { 0 };
    unsigned char encryptedInputPassword[MAX_LENGTH * 2] = { 0 };
    unsigned char buffer[MAX_LENGTH * 2] = { 0 };

    strncpy((char*)encryptedInputUserName, inputUserName, MAX_LENGTH - 1);
    Encrypt((unsigned char*)encryptedInputUserName, (unsigned char*)KEY);

    printf("Encrypted Username: %s\n", encryptedInputUserName);


    inputPassword = get_password();

    if (isValidPassword(inputPassword, false) == false && isValidUsername(inputUserName, false) == false) {
        
        printf("    Error: Incorrect username or password.\n");
        return;
    }
    strncpy((char*)encryptedInputPassword, inputPassword, MAX_LENGTH - 1);
    Encrypt((unsigned char*)encryptedInputPassword, (unsigned char*)KEY);
    // select@username@password@where@username@123

    unsigned char sql_command[120 + 14 + 35 + 1] = { 0 };
    
    strcpy(sql_command, "select@@@role@@@where@@@username@@@");
    strncat(sql_command, encryptedInputUserName, MAX_LENGTH * 2);
    strcat(sql_command, "@@@password@@@");
    strncat(sql_command, encryptedInputPassword, MAX_LENGTH * 2);
    
    write(g_client_socket, sql_command, strlen(sql_command));
    read(g_client_socket, buffer, MAX_LENGTH * 2);

    printf("Buffer: %s\n", buffer);


    bool isUserInDB = false;
    
    if (!strcmp(buffer , "Empty qeury")){ 
        isUserInDB = true;
    }
    // Checking it the server accepted the credentials and the user name is HarelMor
    if(isUserInDB == true)
    {
        if(strcmp(ENCRYPTED_MANAGER_USERNAME, encryptedInputUserName) == 0)
        {
            if(strcmp(ENCRYPTED_MANAGER_PASSWORD, encryptedInputPassword) == 0){
                
                managerLoggedIn(inputUserName);
            }
            else
            {
                printf("    Error: Incorrect username or password2.\n");
            }

        }
        else
        {
            guestLoggedIn((char*)encryptedInputUserName, inputUserName);
        }
    }
    else
    {
        printf("    Error: Incorrect username or password1.\n");
    }

    return;
}

