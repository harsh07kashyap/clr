// Problem 4: RSA (simple version)
#include <stdio.h>

// Calculates (base^exp) % n by multiplying one step at a time
long long power(long long base, long long exp, long long n) {
    long long result = 1;
    for (long long i = 0; i < exp; i++)
        result = (result * base) % n;
    return result;
}

int main() {
    long long p, q, e, d, msg;

    printf("Enter two primes p and q: ");
    scanf("%lld %lld", &p, &q);

    long long n = p * q;                 // n = p x q
    long long phi = (p - 1) * (q - 1);   // phi = (p-1)(q-1)

    printf("Enter public exponent e (coprime with %lld): ", phi);
    scanf("%lld", &e);

    // Find private key d such that (e * d) % phi == 1
    for (d = 1; d < phi; d++)
        if ((e * d) % phi == 1)
            break;

    printf("n = %lld, phi(n) = %lld\n", n, phi);
    printf("Public key  (e, n) = (%lld, %lld)\n", e, n);
    printf("Private key (d, n) = (%lld, %lld)\n", d, n);

    printf("Enter message (number less than %lld): ", n);
    scanf("%lld", &msg);

    long long cipher = power(msg, e, n);     // C = M^e mod n
    long long plain  = power(cipher, d, n);  // M = C^d mod n

    printf("Ciphertext : %lld\n", cipher);
    printf("Decrypted  : %lld\n", plain);
    return 0;
}
