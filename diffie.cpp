#include <bits/stdc++.h>
using namespace std;

long long mod_pow(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1)
            result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

bool is_prime(long long n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (long long i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    return true;
}

vector<long long> prime_factors(long long n) {
    vector<long long> factors;
    for (long long i = 2; i * i <= n; ++i) {
        if (n % i == 0) {
            factors.push_back(i);
            while (n % i == 0)
                n /= i;
        }
    }
    if (n > 1)
        factors.push_back(n);
    return factors;
}

bool is_primitive_root(long long g, long long p) {
    if (!is_prime(p)) return false;
    long long phi = p - 1;
    vector<long long> factors = prime_factors(phi);
    for (long long f : factors) {
        if (mod_pow(g, phi / f, p) == 1)
            return false;
    }
    return true;
}

int main() {
    cout << "=== Diffie-Hellman Key Exchange ===\n\n";

    long long q, alpha;

    cout << "Enter prime number q: ";
    cin >> q;
    if (!is_prime(q)) {
        cerr << "Error: q is not a prime number.\n";
        return 1;
    }

    cout << "Enter primitive root α: ";
    cin >> alpha;
    if (!is_primitive_root(alpha, q)) {
        cerr << "Error: " << alpha << " is NOT a primitive root modulo " << q << ".\n";
        return 1;
    }

    cout << "Verified: q is prime and alpha is a valid primitive root.\n\n";

    long long a, b;
    char choice;
    cout << "Do you want to enter private keys for Alice and Bob? (y/n): ";
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        cout << "Enter Alice's private key XA (0 < XA < q): ";
        cin >> a;
        cout << "Enter Bob's private key XB (0 < XB < q): ";
        cin >> b;
    } else {
        srand(time(0));
        a = 2 + rand() % (q - 3);
        b = 2 + rand() % (q - 3);
        cout << "Randomly chosen Alice's private key XA = " << a << "\n";
        cout << "Randomly chosen Bob's private key XB = " << b << "\n";
    }

    long long YA = mod_pow(alpha, a, q);
    long long YB = mod_pow(alpha, b, q);

    cout << "\nAlice computes public key YA = α^XA mod q = " << YA << "\n";
    cout << "Bob   computes public key YB = α^XB mod q = " << YB << "\n";

    long long K_alice = mod_pow(YB, a, q);
    long long K_bob   = mod_pow(YA, b, q);

    cout << "\nAlice computes shared secret K = YB^XA mod q = " << K_alice << "\n";
    cout << "Bob   computes shared secret K = YA^XB mod q = " << K_bob << "\n";

    if (K_alice == K_bob)
        cout << "\nShared secret established successfully: K = " << K_alice << "\n";
    else
        cout << "\nError: Shared secrets do not match!\n";

    return 0;
}
