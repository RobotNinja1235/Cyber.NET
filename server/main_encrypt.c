#include <string.h>
#include <stdio.h>

#include "aes.h"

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

int main()
{
    FILE* ptr;
    char plaintext[1024];
    ptr = fopen("encrypt.txt", "r");
    
    if (NULL == ptr) {
        printf("file can't be opened \n");
    }
    
    printf("content of this file are \n");
    
    fgets(plaintext, 1024, ptr);
    fclose(ptr);

    //char plaintext[] = {"HarelMor"}; // =>  ��Z�6@��韊2C
    unsigned char encryptedText[MAX_LENGTH * 2] = { 0 };
    strncpy((char*)encryptedText, plaintext, MAX_LENGTH - 1);
    Encrypt(encryptedText, (unsigned char*)KEY);
    printf("\n");
    printf("Encrypted Text in hexadecimal format: ");
    for (int i = 0; i < strlen((char*)encryptedText); i++) {
        printf("\\x%02x", encryptedText[i]);
    }
    printf("\n");

    return 0;
}