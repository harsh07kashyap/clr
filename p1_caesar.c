// Problem 1: Caesar Cipher - encryption and decryption
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Shift every letter by 'shift' positions (use negative shift to decrypt)
void caesar(char *text, int shift) {
    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        if (isupper(c))
            text[i] = 'A' + ((c - 'A' + shift) % 26 + 26) % 26;
        else if (islower(c))
            text[i] = 'a' + ((c - 'a' + shift) % 26 + 26) % 26;
        // non-letters are left unchanged
    }
}

int main() {
    char text[200];
    int key;

    printf("Enter plaintext: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';          // remove newline
    printf("Enter key (shift): ");
    scanf("%d", &key);

    caesar(text, key);
    printf("Ciphertext : %s\n", text);

    caesar(text, -key);
    printf("Decrypted  : %s\n", text);
    return 0;
}
