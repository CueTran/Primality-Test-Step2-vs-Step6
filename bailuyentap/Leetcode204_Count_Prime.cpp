#include <iostream>
#include <vector>
using namespace std;

// Đếm số lượng số nguyên tố nhỏ hơn n bằng Sàng Eratosthenes
int countPrimes(int n) {
    if (n <= 2) return 0;

    vector<int> isPrime(n, 1); // 1: số nguyên tố, 0: hợp số
    isPrime[0] = 0;
    isPrime[1] = 0;

    // Sàng các bội số bắt đầu từ i * i
    for (int i = 2; (long long)i * i < n; i++) {
        if (isPrime[i] == 1) {
            for (int j = i * i; j < n; j += i) {
                isPrime[j] = 0;
            }
        }
    }

    // Đếm các số còn lại là số nguyên tố
    int count = 0;
    for (int i = 2; i < n; i++) {
        if (isPrime[i] == 1) count++;
    }
    return count;
}

int main() {
    int n;
    cin >> n;
    cout << countPrimes(n) << "\n";
    return 0;
}   