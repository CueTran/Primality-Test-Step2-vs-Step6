#include <iostream>
#include <vector>
using namespace std;

// Sàng phân đoạn liệt kê số nguyên tố trong đoạn [m, n]
void segmentedSieve(long long m, long long n) {
    int len = n - m + 1;
    vector<int> isPrime(len, 1);
    if (m == 1) isPrime[0] = 0; // Số 1 không phải số nguyên tố

    for (long long i = 2; i * i <= n; i++) {
        // Tìm bội nhỏ nhất của i trong [m, n], nhưng không nhỏ hơn i * i
        long long start = ((m + i - 1) / i) * i;
        if (start < i * i) start = i * i;

        // Đánh dấu các bội của i là hợp số
        for (long long j = start; j <= n; j += i) {
            isPrime[j - m] = 0;
        }
    }

    // In các số nguyên tố tìm được
    for (int i = 0; i < len; i++) {
        if (isPrime[i] == 1) {
            cout << m + i << "\n";
        }
    }
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long m, n;
        cin >> m >> n;
        segmentedSieve(m, n);
        if (t > 0) cout << "\n";
    }
    return 0;
}