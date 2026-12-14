#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <chrono>
#include <iomanip>
#include <random>

using namespace std;
using namespace chrono;

// Khai báo 4 hàm từ tệp src/algorithms.cpp
bool is_prime_step2(long long n);
long long count_divisions_step2(long long n);
bool is_prime_step6(long long n);
long long count_divisions_step6(long long n);

// Hàm Bước +1 cơ bản dùng làm đáp án mẫu để kiểm tra tính đúng đắn
bool is_prime_step1_ref(long long n) {
    if (n < 2) return false;
    for (long long i = 2; i <= n / i; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

// 1. KIỂM THỬ TÍNH ĐÚNG ĐẮN (SO KHỚP 100%)
bool run_correctness_tests() {
    for (long long n = -5; n <= 10000; n++) {
        bool ref = is_prime_step1_ref(n);
        if (is_prime_step2(n) != ref || is_prime_step6(n) != ref) {
            cout << "[LOI] Sai ket qua tai n = " << n << "\n";
            return false;
        }
    }

    mt19937_64 rng(2026);
    uniform_int_distribution<long long> dist(100000LL, 1000000000000LL);
    for (int i = 0; i < 500; i++) {
        long long x = dist(rng);
        bool ref = is_prime_step1_ref(x);
        if (is_prime_step2(x) != ref || is_prime_step6(x) != ref) {
            cout << "[LOI] Sai ket qua tai so ngau nhien x = " << x << "\n";
            return false;
        }
    }

    cout << "[OK] Kiem thu tinh dung dan dat 100%!\n";
    return true;
}

// Tính trung bình cộng bằng vòng lặp for cơ bản
double calc_mean(double a[], int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    return sum / n;
}

// Tính độ lệch chuẩn bằng vòng lặp for cơ bản
double calc_std(double a[], int n, double mean) {
    double sq_sum = 0;
    for (int i = 0; i < n; i++) {
        sq_sum += (a[i] - mean) * (a[i] - mean);
    }
    return sqrt(sq_sum / n);
}

int main() {
    if (!run_correctness_tests()) return 1;

    ifstream f_cases("data/test_cases.txt");
    ifstream f_rand("data/random_samples.txt");

    if (!f_cases || !f_rand) {
        cout << "[LOI] Chua co du lieu trong thu muc data/. Hay chay generate_data truoc!\n";
        return 1;
    }

    // File 1: Số liệu thô từng lần chạy (5 lần cho mỗi mức)
    ofstream raw_file("results/raw_trials.csv");
    raw_file << "digits,trial,even_n,prime_n,"
             << "best6_ns,rand2_mean_ns,rand6_mean_ns,worst2_ns,worst6_ns\n";

    // File 2: Bảng thống kê trung bình & độ lệch chuẩn (dùng cho plot_charts.py)
    ofstream summary_file("results/benchmark_results.csv");
    summary_file << "digits,even_n,prime_n,"
                 << "best_mean_ns,best_std_ns,"
                 << "rand2_mean_ns,rand2_std_ns,rand6_mean_ns,rand6_std_ns,"
                 << "worst2_mean_ns,worst2_std_ns,worst6_mean_ns,worst6_std_ns,"
                 << "div_best,div_rand2_mean,div_rand6_mean,div_worst2,div_worst6\n";

    const int NUM_TRIALS = 5;
    const int RANDOM_SAMPLES = 1000;
    long long rand_nums[1000];
    long long total_true = 0; // Biến đếm kết quả để trình biên dịch -O2 không bỏ qua phép đo

    int d;
    long long even_n, prime_n;

    // Đọc từng mức kích thước d trong file test_cases.txt
    while (f_cases >> d >> even_n >> prime_n) {
        // Đọc 1000 số ngẫu nhiên tương ứng của mức d
        for (int i = 0; i < RANDOM_SAMPLES; i++) {
            f_rand >> rand_nums[i];
        }

        // 1. Đếm số phép chia lấy dư (%)
        long long div_best = count_divisions_step6(even_n);
        long long div_w2   = count_divisions_step2(prime_n);
        long long div_w6   = count_divisions_step6(prime_n);

        double div_r2 = 0, div_r6 = 0;
        for (int i = 0; i < RANDOM_SAMPLES; i++) {
            div_r2 += count_divisions_step2(rand_nums[i]);
            div_r6 += count_divisions_step6(rand_nums[i]);
        }
        div_r2 /= RANDOM_SAMPLES;
        div_r6 /= RANDOM_SAMPLES;

        // 2. Đo thời gian 5 lần độc lập
        double t_best[5], t_r2[5], t_r6[5], t_w2[5], t_w6[5];

        for (int tr = 0; tr < NUM_TRIALS; tr++) {
            // Best-case (lặp 1000 lần rồi chia 1000 để đo chính xác thời gian rất nhỏ)
            auto start = steady_clock::now();
            for (int r = 0; r < 1000; r++) total_true += is_prime_step6(even_n);
            auto end = steady_clock::now();
            t_best[tr] = duration<double, nano>(end - start).count() / 1000.0;

            // Random-case Bước +2
            start = steady_clock::now();
            for (int i = 0; i < RANDOM_SAMPLES; i++) total_true += is_prime_step2(rand_nums[i]);
            end = steady_clock::now();
            t_r2[tr] = duration<double, nano>(end - start).count() / RANDOM_SAMPLES;

            // Random-case Bước +6
            start = steady_clock::now();
            for (int i = 0; i < RANDOM_SAMPLES; i++) total_true += is_prime_step6(rand_nums[i]);
            end = steady_clock::now();
            t_r6[tr] = duration<double, nano>(end - start).count() / RANDOM_SAMPLES;

            // Worst-case Bước +2
            start = steady_clock::now();
            total_true += is_prime_step2(prime_n);
            end = steady_clock::now();
            t_w2[tr] = duration<double, nano>(end - start).count();

            // Worst-case Bước +6
            start = steady_clock::now();
            total_true += is_prime_step6(prime_n);
            end = steady_clock::now();
            t_w6[tr] = duration<double, nano>(end - start).count();

            // Ghi ngay 1 dòng vào file số liệu thô raw_trials.csv
            raw_file << d << "," << (tr + 1) << "," << even_n << "," << prime_n << ","
                     << fixed << setprecision(2)
                     << t_best[tr] << "," << t_r2[tr] << "," << t_r6[tr] << ","
                     << t_w2[tr] << "," << t_w6[tr] << "\n";
        }

        // 3. Tính trung bình & độ lệch chuẩn rồi ghi vào benchmark_results.csv
        double mb  = calc_mean(t_best, NUM_TRIALS), sb  = calc_std(t_best, NUM_TRIALS, mb);
        double mr2 = calc_mean(t_r2, NUM_TRIALS),   sr2 = calc_std(t_r2, NUM_TRIALS, mr2);
        double mr6 = calc_mean(t_r6, NUM_TRIALS),   sr6 = calc_std(t_r6, NUM_TRIALS, mr6);
        double mw2 = calc_mean(t_w2, NUM_TRIALS),   sw2 = calc_std(t_w2, NUM_TRIALS, mw2);
        double mw6 = calc_mean(t_w6, NUM_TRIALS),   sw6 = calc_std(t_w6, NUM_TRIALS, mw6);

        summary_file << d << "," << even_n << "," << prime_n << ","
                     << fixed << setprecision(2)
                     << mb << "," << sb << ","
                     << mr2 << "," << sr2 << "," << mr6 << "," << sr6 << ","
                     << mw2 << "," << sw2 << "," << mw6 << "," << sw6 << ","
                     << div_best << "," << div_r2 << "," << div_r6 << ","
                     << div_w2 << "," << div_w6 << "\n";

        cout << "[XONG] Da do muc d = " << d << "\n";
    }

    cout << "[HOAN TAT] Tong lan tra ve true (kiem chung): " << total_true << "\n";
    return 0;
}   