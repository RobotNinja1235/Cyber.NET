#include <string.h>
#include <stdio.h>

#include "aes.h"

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

void hexStringToBytes(const char* hexString, unsigned char* byteArray, size_t* byteArrayLength) {
    size_t hexStringLength = strlen(hexString);
    *byteArrayLength = 0;
    unsigned int byte;
    for (size_t i = 0; i < hexStringLength;i += 4) {
        if (hexString[i] == '\\' && hexString[i + 1] == 'x') {
            sscanf(hexString + i + 2, "%2x", &byte);
            byteArray[*byteArrayLength] = (unsigned char)byte;
            (*byteArrayLength)++;
        }
        
    }
}


int main() {
    FILE* ptr;
    char encryptedText[1024];
    char plainText[1024];

    size_t plainTextLength = 0;

    ptr = fopen("decrypt.txt", "rb");    
    
    if (NULL == ptr) {
        printf("file can't be opened \n");
        exit(1);
    }
    
    size_t bytesRead = fread(encryptedText, 1, sizeof(encryptedText) - 1, ptr);

    fclose(ptr);

    encryptedText[bytesRead] = '\0';

    hexStringToBytes(encryptedText, plainText, &plainTextLength);
    //fputs(plainText, stdout);

    Decrypt((unsigned char*)plainText, (unsigned char*)KEY);
    
    fputs(plainText, stdout);
    
    return 0;
}
