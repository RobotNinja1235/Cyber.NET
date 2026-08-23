#ifndef MANAGER_HEADER
#define MANAGER_HEADER

#define ENCRYPTED_MANAGER_USERNAME "\x03\x18\xCA\xE3\x5A\xAD\x36\x40\x02\xB2\xBA\xE9\x9F\x8A\x32\x43" // HarelMor
#define ENCRYPTED_MANAGER_PASSWORD "\x3c\xe7\x0f\x09\xd1\x06\x77\xc6\x98\x52\xd5\x39\x3e\x6c\xd9\xfd" // B2ff6r0v6rf10w!

#define ENCRYPTED_SYSTEM_PASSWORD "\x38\x1d\x69\x7d\x7b\x5c\xc1\x94\x12\x76\x5a\x1c\x92\x8e\xb6\xdd" // $ystemPassw0rd

#define MAX_LENGTH 30
#include <stdbool.h>

void DecryptAndPrintFile(const char* filePath, unsigned char* key);
void WriteInDataFile(const char* dataToWrite);
void PrintAllUsers();
void UpdatePersonalDetailsOfUsers();
void DeleteDataFile();
void managerLoggedIn(char* userName);
void DeleteUserByUsername();


#endif