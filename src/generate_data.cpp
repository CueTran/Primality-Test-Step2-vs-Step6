#include <iostream>
#include <fstream>
#include <random>

using namespace std;

// Hàm kiểm tra nguyên tố (Bước +6) để tìm số nguyên tố lớn nhất < 10^d
bool check_prime(long long n) {
    if (n < 2) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (long long i = 5; i <= n / i; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// Tìm số nguyên tố lớn nhất nhỏ hơn limit (tạo dữ liệu Worst-case)
long long find_largest_prime(long long limit) {
    long long x = limit - 1;
    if (x % 2 == 0) x--; // Bắt đầu từ số lẻ
    while (x >= 2) {
        if (check_prime(x)) return x;
        x -= 2;
    }
    return 2;
}

int main() {
    int digits_list[9] = {3, 5, 7, 9, 11, 13, 14, 15, 16};
    int RANDOM_SAMPLES = 1000;

    // Bộ sinh số ngẫu nhiên 64-bit, cố định seed = 2026 để kết quả luôn giống nhau
    mt19937_64 rng(2026);

    ofstream f_cases("data/test_cases.txt");
    ofstream f_rand("data/random_samples.txt");

    for (int idx = 0; idx < 9; idx++) {
        int d = digits_list[idx];

        // Tính 10^(d-1) và 10^d - 1
        long long low = 1;
        for (int k = 1; k < d; k++) low *= 10;
        long long high = low * 10 - 1;

        long long even_n = high - 1;                      // Best-case (số chẵn)
        long long prime_n = find_largest_prime(high + 1); // Worst-case (số nguyên tố)

        // Ghi vào file test_cases.txt: d even_n prime_n
        f_cases << d << " " << even_n << " " << prime_n << "\n";

        // Sinh 1000 số ngẫu nhiên trong đoạn [low, high] ghi vào random_samples.txt
        uniform_int_distribution<long long> dist(low, high);
        for (int i = 0; i < RANDOM_SAMPLES; i++) {
            f_rand << dist(rng) << " ";
        }
        f_rand << "\n";

        cout << "[DA SINH] d = " << d << " | prime_n = " << prime_n << "\n";
    }

    f_cases.close();
    f_rand.close();
    cout << "[HOAN TAT] Da tao xong du lieu trong thu muc data/\n";
    return 0;
}