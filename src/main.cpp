#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

using namespace std;

typedef long long ll;

// Khai báo các hàm từ tệp src/algorithms.cpp
bool is_prime_step2(ll n);
bool is_prime_step6(ll n);
ll count_divisions_step2(ll n);
ll count_divisions_step6(ll n);

// Tìm số nguyên tố lớn nhất nhỏ hơn mốc 10^d để làm dữ liệu trường hợp xấu nhất
ll find_largest_prime_below(ll limit) {
    for (ll x = limit - 1; x >= 2; x--) {
        if (is_prime_step6(x)) return x;
    }
    return 2;
}

// Tính giá trị trung bình của mẫu đo
double calculate_mean(const vector<double>& values) {
    double sum = 0.0;
    for (int i = 0; i < (int)values.size(); i++) {
        sum += values[i];
    }
    return sum / values.size();
}

// Tính độ lệch chuẩn mẫu sau k lần chạy
double calculate_std_dev(const vector<double>& values, double mean) {
    int k = (int)values.size();
    if (k <= 1) return 0.0;
    double sq_diff_sum = 0.0;
    for (int i = 0; i < k; i++) {
        double diff = values[i] - mean;
        sq_diff_sum += diff * diff;
    }
    return sqrt(sq_diff_sum / (k - 1));
}

// Phần 1: Kiểm tra tính đúng đắn trên các số biên và 10,000 số tự nhiên đầu tiên
void run_correctness_tests() {
    cout << "1. KIEM TRA TINH DUNG DAN:\n";

    ll edge_inputs[] = {-5, 0, 1, 2, 3, 4, 5, 9, 15, 25, 49, 97, 997};
    bool expected[]  = {false, false, false, true, true, false, true, false, false, false, false, true, true};

    for (int i = 0; i < 13; i++) {
        if (is_prime_step2(edge_inputs[i]) != expected[i] || is_prime_step6(edge_inputs[i]) != expected[i]) {
            cout << "   [LOI] Sai ket qua tai n = " << edge_inputs[i] << "\n";
            exit(1);
        }
    }

    for (int x = 1; x <= 10000; x++) {
        if (is_prime_step2(x) != is_prime_step6(x)) {
            cout << "   [LOI] Hai thuat toan lech nhau tai n = " << x << "\n";
            exit(1);
        }
    }

    cout << "   -> Dat 100% (Khop hoan toan tren cac so bien va 10,000 so dau tien).\n\n";
}

// Phần 2: Đo thời gian và đếm phép chia trên 9 mức kích thước (mỗi mức chạy 5 lần)
void run_benchmarks() {
    cout << "2. CHAY THUC NGHIEM (9 MUC KICH THUOC x 5 LAN CHAY / MUC):\n";

    ofstream fout("results/benchmark_results.csv");
    if (!fout.is_open()) {
        cout << "   [LOI] Khong mo duoc file results/benchmark_results.csv\n";
        exit(1);
    }

    fout << "digits,prime_n,"
         << "best_mean_ns,best_std_ns,"
         << "rand6_mean_ns,rand6_std_ns,"
         << "worst2_mean_ns,worst2_std_ns,"
         << "worst6_mean_ns,worst6_std_ns,"
         << "div_best,div_rand6_mean,div_worst2,div_worst6\n";

    int digit_sizes[]   = {3, 5, 7, 9, 11, 13, 14, 15, 16};
    int inner_repeats[] = {20000, 5000, 1000, 300, 80, 20, 8, 3, 1};
    int num_sizes = 9;
    const int NUM_TRIALS = 5;
    const int NUM_RANDOM_SAMPLES = 1000;

    // Bộ sinh số ngẫu nhiên 64-bit chuẩn của C++ với hạt giống cố định (seed = 2026)
    mt19937_64 rng(2026);
    ll prime_counter = 0; // Biến đếm dùng để in ra cuối chương trình, tránh trình biên dịch bỏ qua vòng lặp

    cout << left << setw(5) << "d"
         << setw(19) << "SNT Worst-case"
         << setw(14) << "Best (ns)"
         << setw(14) << "Rand+6 (ns)"
         << setw(15) << "Worst+2 (ns)"
         << setw(15) << "Worst+6 (ns)" << "\n";

    for (int idx = 0; idx < num_sizes; idx++) {
        int d = digit_sizes[idx];
        int repeats = inner_repeats[idx];

        ll upper_bound = 1;
        for (int p = 0; p < d; p++) upper_bound *= 10LL;
        ll lower_bound = upper_bound / 10LL;

        ll worst_prime = find_largest_prime_below(upper_bound); // Trường hợp xấu nhất (số nguyên tố)
        ll best_even   = upper_bound - 2;                       // Trường hợp tốt nhất O(1) (số chẵn)

        uniform_int_distribution<ll> dist(lower_bound, upper_bound - 1);

        vector<double> trial_best(NUM_TRIALS), trial_rand6(NUM_TRIALS);
        vector<double> trial_worst2(NUM_TRIALS), trial_worst6(NUM_TRIALS);
        ll total_div_rand6 = 0;

        for (int trial = 0; trial < NUM_TRIALS; trial++) {
            // 1. Đo trường hợp tốt nhất Best-case (số chẵn)
            auto t1 = chrono::steady_clock::now();
            for (int k = 0; k < 20000; k++) {
                if (is_prime_step6(best_even)) prime_counter++;
            }
            auto t2 = chrono::steady_clock::now();
            trial_best[trial] = chrono::duration<double, nano>(t2 - t1).count() / 20000.0;

            // 2. Đo trường hợp ngẫu nhiên Random-case (1000 số ngẫu nhiên với Bước +6)
            vector<ll> random_samples(NUM_RANDOM_SAMPLES);
            for (int i = 0; i < NUM_RANDOM_SAMPLES; i++) random_samples[i] = dist(rng);

            auto t3 = chrono::steady_clock::now();
            for (int i = 0; i < NUM_RANDOM_SAMPLES; i++) {
                if (is_prime_step6(random_samples[i])) prime_counter++;
            }
            auto t4 = chrono::steady_clock::now();
            trial_rand6[trial] = chrono::duration<double, nano>(t4 - t3).count() / NUM_RANDOM_SAMPLES;

            for (int i = 0; i < NUM_RANDOM_SAMPLES; i++) {
                total_div_rand6 += count_divisions_step6(random_samples[i]);
            }

            // 3. Đo trường hợp xấu nhất Worst-case với Bước nhảy +2
            auto t5 = chrono::steady_clock::now();
            for (int k = 0; k < repeats; k++) {
                if (is_prime_step2(worst_prime)) prime_counter++;
            }
            auto t6 = chrono::steady_clock::now();
            trial_worst2[trial] = chrono::duration<double, nano>(t6 - t5).count() / repeats;

            // 4. Đo trường hợp xấu nhất Worst-case với Bước nhảy +6
            auto t7 = chrono::steady_clock::now();
            for (int k = 0; k < repeats; k++) {
                if (is_prime_step6(worst_prime)) prime_counter++;
            }
            auto t8 = chrono::steady_clock::now();
            trial_worst6[trial] = chrono::duration<double, nano>(t8 - t7).count() / repeats;
        }

        double mean_best = calculate_mean(trial_best), std_best = calculate_std_dev(trial_best, mean_best);
        double mean_rand = calculate_mean(trial_rand6), std_rand = calculate_std_dev(trial_rand6, mean_rand);
        double mean_w2   = calculate_mean(trial_worst2), std_w2 = calculate_std_dev(trial_worst2, mean_w2);
        double mean_w6   = calculate_mean(trial_worst6), std_w6 = calculate_std_dev(trial_worst6, mean_w6);

        ll div_best         = count_divisions_step6(best_even);
        double div_rand_avg = (double)total_div_rand6 / (NUM_TRIALS * NUM_RANDOM_SAMPLES);
        ll div_w2           = count_divisions_step2(worst_prime);
        ll div_w6           = count_divisions_step6(worst_prime);

        fout << d << "," << worst_prime << ","
             << fixed << setprecision(2)
             << mean_best << "," << std_best << ","
             << mean_rand << "," << std_rand << ","
             << mean_w2 << "," << std_w2 << ","
             << mean_w6 << "," << std_w6 << ","
             << div_best << "," << div_rand_avg << "," << div_w2 << "," << div_w6 << "\n";

        cout << left << setw(5) << d
             << setw(19) << worst_prime
             << fixed << setprecision(1)
             << setw(14) << mean_best
             << setw(14) << mean_rand
             << setw(15) << mean_w2
             << setw(15) << mean_w6 << "\n";
    }

    fout.close();
    cout << "\n   -> Da luu bang so lieu vao results/benchmark_results.csv (Tong SNT kiem tra: " << prime_counter << ")\n";
}

int main() {
    run_correctness_tests();
    run_benchmarks();
    return 0;
}
