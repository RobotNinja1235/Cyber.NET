#ifndef USER_HEADER
#define USER_HEADER

#include <stdint.h>

void Encrypt(unsigned char* plaintext, unsigned char* key);
void Decrypt(unsigned char* ciphertext, unsigned char* key);

char* get_password();
void create_user(const char* userName, const char* password, const char* role, const char* phoneNumber, const char* email);
void LogIn();

#endif