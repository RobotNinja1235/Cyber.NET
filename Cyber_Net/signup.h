#ifndef SIGNUP_HEADER
#define SIGNUP_HEADER

#include <stdbool.h>

bool isValidUsername(const char* username);
bool isValidPassword(const char* password, bool isNeedToPrint);
bool isValidRole(const char* role);
bool isValidPhoneNumber(const char* phoneNumber);
bool isValidEmail(const char* email);
void SignUp();

//int g_client_socket = -1;

#endif
