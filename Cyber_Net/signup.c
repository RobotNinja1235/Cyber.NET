#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "guest.h"
#include "aes.h"
#include "user.h"
#include "manager.h"

#define DATA_TEXT_FILE_PATH "data.txt"

#define MAX_LENGTH 30
#define KEY "#Hare1M0r:)abcdz"

#define AES_BLOCK_SIZE 16 

bool isValidPassword(const char* password, bool isNeedToPrint) {
    bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
    size_t length = strlen(password);

    if (length > 16) {
        printf("Error: The password must be under 16 characters\n\n");
        return false;
    }

    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) hasDigit = true;
        else if (islower(password[i])) hasLower = true;
        else if (isupper(password[i])) hasUpper = true;
        else if (ispunct(password[i])) hasSpecial = true;
    }

    if (hasUpper && hasLower && hasDigit && hasSpecial) {
        return true;
    }
    else {
        if (isNeedToPrint == true) {
            printf("\nError:\n");
            if (!hasDigit) printf("Password must include at least one digit.\n");
            if (!hasLower) printf("Password must include at least one lowercase letter.\n");
            if (!hasUpper) printf("Password must include at least one uppercase letter.\n");
            if (!hasSpecial) printf("Password must include at least one special character.\n");
            printf("\n");
        }

        return false;
    }
}

bool isValidUsername(const char* userName) {

    size_t length = strlen(userName);
    if (length < 4 || length > 16){ // between 4 to 16 chars its ok
        return false;
    }
    int count = 0;
    for (int i = 0; userName[i] != '\0'; i++) {
        if (isupper(userName[i])) {
            count++;
        }
    }

    if (count < 2) {
        if (count == 1)
            printf("    Error: The Username must contain your full name.\n\n");
        if (count == 0)
            printf("    Error: The Username must contain Uppercase Letters.\n\n");
        return false;
    }
    return true;
}

bool isValidRole(const char* role) {
    size_t length = strlen(role);
    if (length < 3 || length > 25)
        return false;
    return true;
}

bool isValidPhoneNumber(const char* phoneNumber) {
    int i = 0;
    int dashCount = 0;

    if (strlen(phoneNumber) != 11) {
        printf("\n1 %s", phoneNumber);
        return false;
        
    }

    while (phoneNumber[i]) {
        if (phoneNumber[i] == '-') {
            dashCount++;
        }
        i++;
    }

    if (dashCount != 1 || !isdigit(phoneNumber[i - 1])) {
        
        printf("\n2 %s", phoneNumber);
        return false;
        
    }

    i = 0;
    if (phoneNumber[i] != '0') {
        printf("\n3 %s", phoneNumber);
        return false;
        
    }
    
    return true;
}

bool isValidEmail(const char* email) {
    size_t length = strlen(email);
    if (length < 7 || length > 30)
        return false;

    bool atFound = false;
    bool dotFound = false;

    for (int i = 0; i < length; i++) {
        char c = email[i];

        if (c == '@') {
            if (atFound || i == 0 || i == length - 1)
                return false;
            atFound = true;
        }
        else if (c == '.') {
            if (!atFound || i == 0 || i == length - 1 || email[i + 1] == '.')
                return false;
            dotFound = true;
        }
        else if (!isalnum(c) && c != '_' && c != '-' && c != '+') {
            return false;
        }
    }

    return atFound && dotFound;
}

void SignUp() {
    char userName[MAX_LENGTH], password[MAX_LENGTH], passwordVerify[MAX_LENGTH];
    char role[MAX_LENGTH], phoneNumber[MAX_LENGTH], email[MAX_LENGTH],inputSystemPass[MAX_LENGTH];
    printf("\nSign Up:\n");
    printf("    # The Username must be your full name without a space, for example: JustinBieber\n");
    printf("    Enter user name: ");
    fgets(userName, sizeof(userName), stdin);
    userName[strcspn(userName, "\n")] = 0; // Remove newline character

    //g_client_socket = client_socket;

    if (!isValidUsername(userName))
        return;

    char encryptedUserName[MAX_LENGTH * 2] = { 0 };
    strncpy((char*)encryptedUserName, userName, MAX_LENGTH - 1);
    Encrypt((unsigned char*)encryptedUserName, (unsigned char*)KEY);

    printf("\n    # The Password must include:\n");
    printf("        At least one digit.\n");
    printf("        At least one lowercase letter.\n");
    printf("        At least one uppercase letter.\n");
    printf("        At least one special character.\n");

    printf("    Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character

    if (!isValidPassword(password, true))
        return;

    printf("    Verify password: ");
    fgets(passwordVerify, sizeof(passwordVerify), stdin);
    passwordVerify[strcspn(passwordVerify, "\n")] = 0; // Remove newline character

    if (strcmp(password, passwordVerify) != 0) {
        printf("    Error: Passwords don't match.\n\n");
        return;
    }

    printf("    Password is valid.\n");

    printf("\n    # In the Role, replace the space with the character \"-\", for example: Network-Technician.\n");
    printf("    Enter role: ");
    fgets(role, sizeof(role), stdin);
    role[strcspn(role, "\n")] = 0; // Remove newline character

    if (!isValidRole(role)) {
        printf("    Error:  The role doesn't exist.\n\n");
        return;
    }

    printf("\n    # In the Phone Number, Enter like the example: 050-0000000.\n");
    printf("    Enter phone number: ");
    fgets(phoneNumber, sizeof(phoneNumber), stdin);
    phoneNumber[strcspn(phoneNumber, "\n")] = 0; // Remove newline character

    if (!isValidPhoneNumber(phoneNumber)) {
        printf("    Error: The phone number doesn't include \"-\".\n\n");
        return;
    }

    printf("\n    # In the Email, Enter like the example: example123@email.com.\n");
    printf("    Enter email: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = 0; // Remove newline character

    for (int i = 0; email[i]; i++) {
        email[i] = tolower(email[i]);
    }

    if (!(isValidEmail(email))) {
        printf("    Error: Invalid email.\n\n");
        return;
    }

    printf("\n    # For Verify Enter System Password: ");

    fgets(inputSystemPass, sizeof(inputSystemPass), stdin);

    inputSystemPass[strcspn(inputSystemPass, "\n")] = 0; // Remove newline character

    unsigned char encryptedinputSystemPass[MAX_LENGTH * 2] = { 0 };
    strncpy((char*)encryptedinputSystemPass, inputSystemPass, MAX_LENGTH - 1);
    Encrypt((unsigned char*)encryptedinputSystemPass, (unsigned char*)KEY);

    // printf("\n");
    // printf("encryptedinputSystemPass: ");
    // for (int i = 0; i < strlen((char*)encryptedinputSystemPass); i++) {
    //     printf("\\x%02x", encryptedinputSystemPass[i]);
    // }
    // printf("\n");

    if (strcmp(ENCRYPTED_SYSTEM_PASSWORD, encryptedinputSystemPass) == 0)
    {
        create_user(userName, password, role, phoneNumber, email);
    }
    
}
