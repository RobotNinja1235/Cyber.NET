#ifndef GUEST_HEADER
#define GUEST_HEADER

#define MAX_LENGTH 30

void PrintMyUser(const char* encryptedUserName);
char* addSpacesBeforeCaps(const char* input);
void DeleteMyUser(const char* encryptedUserName);
void ChangePassword(char* encryptedUserName);
void guestLoggedIn(char* encryptedUserName, char* userName);

#endif
