# Thực nghiệm Đánh giá Hiệu năng Giải thuật Kiểm tra Số nguyên tố (Bước nhảy +2 và Bước nhảy +6)

Dự án thực nghiệm thuộc học phần **Thiết kế và Phân tích Thuật toán** (Đề 8), tập trung cài đặt, kiểm thử tính đúng đắn và đo lường độ phức tạp thời gian thực tế của hai giải thuật kiểm tra số nguyên tố cải tiến bằng **Bước nhảy +2** và **Bước nhảy +6 ($6k \pm 1$)** so với mốc lý thuyết $O(\sqrt{n})$.

* **Sinh viên thực hiện:** Trần Đồng Khuê (MSSV: 2551010121) 
* **Ngôn ngữ & Công cụ:** C++17 (`g++ -O2`), Python 3 (`matplotlib`)
* **Tham số thực nghiệm:** Khảo sát **9 mức kích thước** $d \approx \log_{10}(n) \in \lbrace 3, 5, 7, 9, 11, 13, 14, 15, 16 \rbrace$ (mỗi mức chạy **5 lần độc lập**), bộ sinh số 64-bit `mt19937_64` với hạt giống cố định `seed = 2026` đảm bảo tính tái tạo dữ liệu.

---

## 1. Cơ sở Lý thuyết và Phân tích Độ phức tạp

| Tiêu chí đánh giá | Bước nhảy +1 *(Lý thuyết)* | Bước nhảy +2 (`is_prime_step2`) | Bước nhảy +6 (`is_prime_step6`) |
| :--- | :---: | :---: | :---: |
| **Quy luật duyệt ước** | Mọi số $i \in [2, \sqrt{n}]$ | Bỏ số chẵn, xét $i$ lẻ | Chỉ xét dạng $6k \pm 1$ |
| **Số phép chia tối đa** | $\approx \sqrt{n}$ | $\approx 0.50\sqrt{n}$ | $\approx 0.33\sqrt{n}$ |
| **Độ phức tạp tốt nhất** | $O(1)$ | $O(1)$ | $O(1)$ |
| **Độ phức tạp xấu nhất** | $O(\sqrt{n})$ | $O(\sqrt{n})$ | $O(\sqrt{n})$ |
| **Bộ nhớ phụ trợ** | $O(1)$ | $O(1)$ | $O(1)$ |

> **Lưu ý cài đặt:** Điều kiện dừng vòng lặp trong C++ sử dụng `i <= n / i` thay cho `i * i <= n` nhằm tránh tràn số nguyên 64-bit `long long` khi $n$ đạt mức $10^{16}$.

---

## 2. Cấu trúc Dự án

```text
Primality-Test-Step2-vs-Step6/
├── charts/
│   ├── chart1_execution_time.png   # Biểu đồ Thời gian thực thi trung bình (thang Log)
│   └── chart2_basic_operations.png # Biểu đồ Số phép chia lấy dư % trung bình (thang Log)
├── results/
│   └── benchmark_results.csv       # Bảng số liệu trung bình và độ lệch chuẩn sau 5 lần chạy
├── src/
│   ├── algorithms.cpp              # Cài đặt is_prime_step2, is_prime_step6 và hàm đếm phép chia (%)
│   └── main.cpp                    # Kiểm thử tính đúng đắn & đo thực nghiệm 9 mức kích thước
├── plot_charts.py                  # Script Python vẽ 2 biểu đồ đánh giá bằng matplotlib
└── README.md                       # Tài liệu mô tả và hướng dẫn tái tạo thực nghiệm
```

---

## 3. Hướng dẫn Biên dịch và Tái tạo Thực nghiệm

### Bước 1: Chạy chương trình C++ (Kiểm thử & Đo hiệu năng)
Biên dịch hai tệp nguồn trong `src/` bằng trình biên dịch `g++` với cờ tối ưu hóa `-O2`:

```bash
g++ -std=c++17 -O2 src/algorithms.cpp src/main.cpp -o main.exe
./main.exe
```

Chương trình sẽ tự động thực hiện tuần tự **3 tác vụ**:
1. **Kiểm thử tính đúng đắn (`run_correctness_tests`):** Đối chiếu kết quả của `is_prime_step2` và `is_prime_step6` trên các giá trị biên cùng toàn bộ **$10,000$ số nguyên dương đầu tiên** (đạt độ chính xác 100%).
2. **Sinh bộ dữ liệu thực nghiệm (`seed = 2026`):** Khởi tạo dữ liệu trên bộ nhớ cho **$9$ mức kích thước** ($d = 3 \dots 16$) theo $3$ kịch bản: số chẵn, $1,000$ số ngẫu nhiên 64-bit và số nguyên tố lớn nhất nhỏ hơn $10^d$.
3. **Đo hiệu năng & Đếm phép toán cơ bản (`run_benchmarks`):** Đo thời gian bằng `std::chrono::steady_clock` (đơn vị `ns`) qua **$5$ lần chạy**, đếm số phép chia lấy dư (`%`) bằng `count_divisions_step2` / `count_divisions_step6` và xuất giá trị trung bình cùng độ lệch chuẩn ra `results/benchmark_results.csv`.

### Bước 2: Chạy Script Python (Vẽ biểu đồ đánh giá)
Cài đặt thư viện `matplotlib` (nếu chưa có) và chạy script xuất **2 đồ thị đánh giá** vào thư mục `charts/`:

```bash
pip install matplotlib
python plot_charts.py
```

---

## 4. Kết quả Thực nghiệm và Đánh giá

### Biểu đồ 1: Thời gian thực thi trung bình (thang Log)
![Biểu đồ Thời gian thực thi](charts/chart1_execution_time.png)

### Biểu đồ 2: Số phép toán cơ bản (`%`) trung bình (thang Log)
![Biểu đồ Số phép toán cơ bản](charts/chart2_basic_operations.png)

### Đối chiếu với Phân tích Lý thuyết

* **Trường hợp tốt nhất (`Best-case` — Số chẵn):** Giải thuật dừng ngay tại phép kiểm tra chia hết cho `2` đầu tiên với `1` phép toán `%` và thời gian hằng số chỉ vài nano giây trên mọi kích thước đầu vào $\rightarrow$ Khớp hoàn toàn với độ phức tạp hằng số $O(1)$.
* **Trường hợp ngẫu nhiên (`Random-case` — Số ngẫu nhiên):** Phần lớn hợp số có ước nguyên tố nhỏ nên bị loại bỏ ngay từ vài vòng lặp đầu tiên, giúp số phép toán cơ bản duy trì ở mức thấp và thời gian chạy nhỏ hơn nhiều so với cận trên lý thuyết.
* **Trường hợp xấu nhất (`Worst-case` — Số nguyên tố lớn):** Giải thuật buộc phải duyệt trọn vẹn đến $\lfloor\sqrt{n}\rfloor$. Cả thời gian thực thi lẫn số phép chia `%` đều tăng theo quy luật $\sqrt{n}$ (tạo thành đường thẳng tuyến tính trên thang đo Log). Nhờ loại bỏ các bội của $2$ và $3$, **Bước nhảy +6 ($6k \pm 1$)** cắt giảm số phép chia từ $0.50\sqrt{n}$ xuống $0.33\sqrt{n}$, cho tốc độ thực tế nhanh hơn **$1.5\times$** so với **Bước nhảy +2** và khoảng **$3\times$** so với mốc chia tuần tự `+1`.