#include <iostream>

using namespace std;

typedef long long ll;

// Kiểm tra số nguyên tố bằng Bước nhảy +2 (bỏ qua toàn bộ số chẵn > 2)
bool is_prime_step2(ll n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;

    for (ll i = 3; i <= n / i; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

// Kiểm tra số nguyên tố bằng Bước nhảy +6 (chỉ xét dạng 6k - 1 và 6k + 1)
bool is_prime_step6(ll n) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;

    for (ll i = 5; i <= n / i; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// Đếm số phép chia lấy dư (%) thực tế của Bước nhảy +2
ll count_divisions_step2(ll n) {
    if (n <= 2) return 0;

    ll div_count = 1; // Phép chia kiểm tra n % 2
    if (n % 2 == 0) return div_count;

    for (ll i = 3; i <= n / i; i += 2) {
        div_count++;
        if (n % i == 0) return div_count;
    }
    return div_count;
}

// Đếm số phép chia lấy dư (%) thực tế của Bước nhảy +6
ll count_divisions_step6(ll n) {
    if (n <= 3) return 0;

    ll div_count = 1; // Phép chia kiểm tra n % 2
    if (n % 2 == 0) return div_count;

    div_count++; // Phép chia kiểm tra n % 3
    if (n % 3 == 0) return div_count;

    for (ll i = 5; i <= n / i; i += 6) {
        div_count++;
        if (n % i == 0) return div_count;

        div_count++;
        if (n % (i + 2) == 0) return div_count;
    }
    return div_count;
}
