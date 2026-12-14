// Problem 6: SHA-1 (simple version) - handles strings up to 55 characters (one 512-bit block)
#include <stdio.h>
#include <string.h>

// Rotate a 32-bit number left by n bits
unsigned int rotl(unsigned int x, int n) {
    return (x << n) | (x >> (32 - n));
}

int main() {
    char text[100];
    unsigned char block[64] = {0};     // one 64-byte block, all zeros to start
    unsigned int w[80];

    printf("Enter a string: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';  // remove newline

    int len = strlen(text);
    if (len > 55) { printf("String too long (max 55 characters)\n"); return 1; }

    // Step 1: padding - message, then 0x80, then zeros, then length in bits at the end
    memcpy(block, text, len);
    block[len] = 0x80;
    block[62] = (len * 8) >> 8;
    block[63] = (len * 8) & 0xFF;

    // Step 2: split the block into sixteen 32-bit words and expand to eighty
    for (int i = 0; i < 16; i++)
        w[i] = (block[4*i] << 24) | (block[4*i+1] << 16) | (block[4*i+2] << 8) | block[4*i+3];
    for (int i = 16; i < 80; i++)
        w[i] = rotl(w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16], 1);

    // Step 3: initial hash values
    unsigned int h0 = 0x67452301, h1 = 0xEFCDAB89, h2 = 0x98BADCFE, h3 = 0x10325476, h4 = 0xC3D2E1F0;
    unsigned int a = h0, b = h1, c = h2, d = h3, e = h4;

    // Step 4: 80 rounds
    for (int i = 0; i < 80; i++) {
        unsigned int f, k;
        if (i < 20)      { f = (b & c) | (~b & d);           k = 0x5A827999; }
        else if (i < 40) { f = b ^ c ^ d;                    k = 0x6ED9EBA1; }
        else if (i < 60) { f = (b & c) | (b & d) | (c & d);  k = 0x8F1BBCDC; }
        else             { f = b ^ c ^ d;                    k = 0xCA62C1D6; }

        unsigned int temp = rotl(a, 5) + f + e + k + w[i];
        e = d;
        d = c;
        c = rotl(b, 30);
        b = a;
        a = temp;
    }

    // Step 5: add to the initial values and print the 160-bit digest in hex
    h0 += a; h1 += b; h2 += c; h3 += d; h4 += e;
    printf("SHA-1 digest: %08x%08x%08x%08x%08x\n", h0, h1, h2, h3, h4);
    return 0;
}
