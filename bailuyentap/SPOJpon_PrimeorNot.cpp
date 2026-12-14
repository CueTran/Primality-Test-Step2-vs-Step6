#include <iostream>
#include <vector>
using namespace std;

// Cộng lấy dư (a + b) % mod tránh tràn số
long long addMod(long long a, long long b, long long mod) {
    if (a >= mod - b) return a - (mod - b);
    return a + b;
}

// Nhân lấy dư (a * b) % mod bằng cách cộng dồn để không tràn long long
long long mulMod(long long a, long long b, long long mod) {
    long long res = 0;
    a %= mod;
    while (b > 0) {
        if (b % 2 == 1) res = addMod(res, a, mod);
        a = addMod(a, a, mod);
        b /= 2;
    }
    return res;
}

// Tính lũy thừa nhanh (base^exp) % mod
long long powMod(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = mulMod(res, base, mod);
        base = mulMod(base, base, mod);
        exp /= 2;
    }
    return res;
}

// Thử xem n có bị lộ là hợp số qua cơ số a không (1: hợp số, 0: vượt qua)
int checkComposite(long long n, long long a, long long d, int s) {
    long long x = powMod(a, d, n);
    if (x == 1 || x == n - 1) return 0;
    for (int r = 1; r < s; r++) {
        x = mulMod(x, x, n);
        if (x == n - 1) return 0;
    }
    return 1;
}

// Kiểm tra số nguyên tố Miller-Rabin (chính xác cho số lớn đến 2^63)
int isPrime(long long n) {
    if (n < 2) return 0;
    if (n == 2 || n == 3) return 1;
    if (n % 2 == 0) return 0;

    // Tách n - 1 = 2^s * d (với d lẻ)
    long long d = n - 1;
    int s = 0;
    while (d % 2 == 0) {
        d /= 2;
        s++;
    }

    // Thử lần lượt với 12 số nguyên tố đầu tiên
    vector<long long> bases = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int i = 0; i < (int)bases.size(); i++) {
        long long a = bases[i];
        if (a >= n) break;
        if (checkComposite(n, a, d, s) == 1) return 0;
    }
    return 1;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        if (isPrime(n) == 1) cout << "YES\n";
        else cout << "NO\n";
    }
    return 0;
}