# Thực nghiệm Đánh giá Hiệu năng Giải thuật Kiểm tra Số nguyên tố (Bước nhảy +2 và Bước nhảy +6)

Dự án thực nghiệm thuộc học phần **Thiết kế và Phân tích Thuật toán**, tập trung cài đặt, kiểm thử tính đúng đắn và đo lường độ phức tạp thời gian thực tế của hai giải thuật kiểm tra số nguyên tố cải tiến là **Bước nhảy +2** (`is_prime_step2`) và **Bước nhảy +6** ($6k \pm 1$, `is_prime_step6`) so với mốc lý thuyết $\Theta(\sqrt{n})$ của **Bước nhảy +1**.

- **Sinh viên thực hiện:** Trần Đồng Khuê (MSSV: 2551010121)
- **Môi trường & Công cụ:** C++17 (`g++ -O2`), Python 3 (`matplotlib`) — CPU x86-64, Windows 11 64-bit, RAM 16 GB
- **Tham số thực nghiệm:** Khảo sát **9 mức kích thước** $d \approx \log_{10}(n) \in \{3, 5, 7, 9, 11, 13, 14, 15, 16\}$ (mỗi mức chạy **5 lần độc lập**), hạt giống cố định `seed = 2026` đảm bảo tính tái tạo dữ liệu.

---

## 1. Cấu trúc Thư mục Dự án

```text
Primality-Test-Step2-vs-Step6/
├── src/
│   ├── generate_data.cpp                 # Script sinh bộ dữ liệu đầu vào cố định (seed = 2026)
│   ├── algorithms.cpp                    # Cài đặt is_prime_step2, is_prime_step6 và hàm đếm phép chia (%)
│   └── main.cpp                          # Kiểm thử tính đúng đắn & đo hiệu năng xuất số liệu thô/tổng hợp
├── data/
│   ├── test_cases.txt                    # Bộ dữ liệu Best-case & Worst-case cho 9 mức kích thước
│   └── random_samples.txt                # Tập 9,000 số ngẫu nhiên 64-bit (1,000 số/mức, seed = 2026)
├── results/
│   ├── raw_trials.csv                    # Số liệu đo đạc thô từng lần chạy (45 lượt chạy: 9 mức x 5 lần lặp)
│   └── benchmark_results.csv             # Bảng thống kê thời gian trung bình, độ lệch chuẩn và số phép chia
├── charts/
│   ├── chart1_execution_time.png         # Đồ thị thời gian thực thi trung bình (ns) theo kích thước đầu vào
│   └── chart2_basic_operations.png       # Đồ thị số phép chia lấy dư cơ bản (%) theo kích thước đầu vào
├── bailuyentap/
│   ├── Leetcode204_Count_Prime.cpp       # LeetCode 204: Đếm số nguyên tố < n (Sàng Eratosthenes)
│   ├── SPOJprime1_Prime_Gerenator.cpp    # SPOJ PRIME1: Liệt kê số nguyên tố đoạn [m, n] (Sàng phân đoạn)
│   └── SPOJpon_PrimeorNot.cpp            # SPOJ PON: Kiểm tra số nguyên tố lớn đến 2^63 (Miller-Rabin)
├── plot_charts.py                        # Script Python xử lý số liệu CSV và xuất 2 đồ thị đối chiếu lý thuyết
└── README.md                             # Tài liệu mô tả dự án, hướng dẫn tái tạo và phân tích kết quả
```

---

## 2. Hướng dẫn Biên dịch và Tái tạo Thực nghiệm

### Bước 1: Sinh bộ dữ liệu đầu vào (`seed = 2026`)

Biên dịch và chạy tệp `src/generate_data.cpp` bằng trình biên dịch `g++`:

```bash
g++ -std=c++17 -O2 src/generate_data.cpp -o generate_data
./generate_data
```

Chương trình sẽ tự động khởi tạo bộ dữ liệu trong thư mục `data/` gồm `test_cases.txt` (số chẵn và số nguyên tố lớn nhất nhỏ hơn $10^d$) và `random_samples.txt` (9,000 số ngẫu nhiên 64-bit).

### Bước 2: Chạy chương trình C++ (Kiểm thử & Đo hiệu năng)

Biên dịch và thực thi bộ đo hiệu năng từ `src/algorithms.cpp` và `src/main.cpp`:

```bash
g++ -std=c++17 -O2 src/algorithms.cpp src/main.cpp -o main
./main
```

Chương trình sẽ tự động thực hiện tuần tự 3 tác vụ:

1. **Kiểm thử tính đúng đắn:** Đối chiếu chéo kết quả của `is_prime_step2` và `is_prime_step6` với mốc cơ sở trên các giá trị biên, 10,000 số nguyên dương đầu tiên và 500 số ngẫu nhiên 64-bit (đạt độ chính xác **100%**).
2. **Đo thời gian thực thi:** Đo bằng đồng hồ `steady_clock` (độ phân giải nano giây `ns`) qua **5 lần lặp độc lập** trên cả 3 kịch bản `Best-case`, `Random-case` và `Worst-case` (sử dụng điều kiện dừng `i <= n / i` để tránh tràn số 64-bit).
3. **Đếm phép toán & Xuất dữ liệu:** Đếm chính xác số phép chia lấy dư `%`, xuất toàn bộ dữ liệu thô ra `results/raw_trials.csv` và bảng tổng hợp thống kê ra `results/benchmark_results.csv`.

### Bước 3: Chạy Script Python (Vẽ biểu đồ đánh giá)

Cài đặt thư viện `matplotlib` (nếu chưa có) và chạy script xuất đồ thị vào thư mục `charts/`:

```bash
pip install matplotlib
python plot_charts.py
```

---

## 3. Kết quả Thực nghiệm & Nhận xét

Biểu đồ Thời gian Thực thi (ns — thang Log)

![Biểu đồ Thời gian Thực thi](charts/chart1_execution_time.png)

Biểu đồ Số phép toán cơ bản (`%` — thang Log)

![Biểu đồ Số phép toán cơ bản](charts/chart2_basic_operations.png)

### Đối chiếu với Phân tích Lý thuyết

- **Trường hợp tốt nhất (`Best-case` — Số chẵn):** Giải thuật dừng ngay tại phép kiểm tra chia hết cho `2` đầu tiên với `1` phép toán `%` và thời gian hằng số chỉ vài nano giây trên mọi kích thước đầu vào $\rightarrow$ Khớp hoàn toàn với độ phức tạp hằng số $\Theta(1)$.
- **Trường hợp ngẫu nhiên (`Random-case` — 1,000 số ngẫu nhiên):** Đa số số tự nhiên chia hết cho `2` (50%), chia hết cho `3` (16.67%) hoặc có ước nguyên tố nhỏ nên bị loại bỏ ngay từ những vòng lặp đầu tiên, giữ số phép chia và thời gian chạy thấp hơn nhiều bậc độ lớn so với cận trên.
- **Trường hợp xấu nhất (`Worst-case` — Số nguyên tố lớn):** Giải thuật buộc phải duyệt trọn vẹn đến $\lfloor\sqrt{n}\rfloor$. Cả thời gian thực thi lẫn số phép chia `%` đều tạo thành đường thẳng tuyến tính trên thang đo Log, bám sát đường tiệm cận lý thuyết $\Theta(\sqrt{n})$. Nhờ loại bỏ các bội của `2` và `3`, **Bước nhảy +6** ($6k \pm 1$) cắt giảm số phép chia tối đa từ $0.50\sqrt{n}$ xuống $0.33\sqrt{n}$ (giảm $1.5\times$ so với **Bước nhảy +2** và $3\times$ so với mốc **Bước nhảy +1**), giúp tốc độ thực thi thực tế nhanh hơn rõ rệt và phù hợp nhất cho các bài toán kiểm tra nguyên tố đơn lẻ tất định với $n \le 10^{16}$.