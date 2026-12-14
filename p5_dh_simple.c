// Problem 5: Diffie-Hellman key exchange (simple version)
#include <stdio.h>

// Calculates (base^exp) % p by multiplying one step at a time
long long power(long long base, long long exp, long long p) {
    long long result = 1;
    for (long long i = 0; i < exp; i++)
        result = (result * base) % p;
    return result;
}

int main() {
    long long p, g, a, b;

    printf("Enter public prime p and generator g: ");
    scanf("%lld %lld", &p, &g);
    printf("Enter Alice's private key a: ");
    scanf("%lld", &a);
    printf("Enter Bob's private key b  : ");
    scanf("%lld", &b);

    long long A = power(g, a, p);   // Alice's public value: A = g^a mod p
    long long B = power(g, b, p);   // Bob's public value:   B = g^b mod p

    long long secretAlice = power(B, a, p);   // Alice computes B^a mod p
    long long secretBob   = power(A, b, p);   // Bob computes   A^b mod p

    printf("Alice sends A = %lld\n", A);
    printf("Bob sends   B = %lld\n", B);
    printf("Alice's shared secret = %lld\n", secretAlice);
    printf("Bob's shared secret   = %lld\n", secretBob);

    if (secretAlice == secretBob)
        printf("Keys match - key exchange successful!\n");
    else
        printf("Keys do not match!\n");
    return 0;
}
