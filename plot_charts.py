import csv
import math
import os
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

# Cấu hình độ phân giải cao và lưới tọa độ cho biểu đồ báo cáo
plt.rcParams["figure.dpi"] = 300
plt.rcParams["savefig.dpi"] = 300
plt.rcParams["font.size"] = 10
plt.rcParams["axes.grid"] = True
plt.rcParams["grid.alpha"] = 0.35
plt.rcParams["grid.linestyle"] = ":"

os.makedirs("charts", exist_ok=True)

# Đọc bảng dữ liệu thực nghiệm từ tệp CSV
with open("results/benchmark_results.csv", mode="r", encoding="utf-8") as f:
    rows = list(csv.DictReader(f))

# Ép kiểu int cho số chữ số d để trục hoành chia đúng tỷ lệ tuyến tính
digits_list = [int(row["digits"]) for row in rows]
n_values    = [float(row["prime_n"]) for row in rows]

# ============================================================================
# BIỂU ĐỒ 1: THỜI GIAN THỰC THI TRUNG BÌNH (THANG LOG) + ĐƯỜNG LÝ THUYẾT O(√n)
# ============================================================================
time_best   = [float(row["best_mean_ns"]) for row in rows]
time_random = [float(row["rand6_mean_ns"]) for row in rows]
time_w2     = [float(row["worst2_mean_ns"]) for row in rows]
time_w6     = [float(row["worst6_mean_ns"]) for row in rows]

# Tính hằng số tỷ lệ c phù hợp nhất cho đường lý thuyết T(n) = c * sqrt(n)
c_step2 = sum(y * math.sqrt(n) for n, y in zip(n_values, time_w2)) / sum(n_values)
c_step6 = sum(y * math.sqrt(n) for n, y in zip(n_values, time_w6)) / sum(n_values)
theory_time_step2 = [c_step2 * math.sqrt(n) for n in n_values]
theory_time_step6 = [c_step6 * math.sqrt(n) for n in n_values]

fig, ax = plt.subplots(figsize=(9.5, 5.4))
ax.plot(digits_list, time_best, marker="s", linewidth=2, color="#2ca02c", label="Best-case (Số chẵn - O(1))")
ax.plot(digits_list, time_random, marker="^", linewidth=2, color="#1f77b4", label="Random-case (Số ngẫu nhiên - Bước +6)")
ax.plot(digits_list, time_w2, marker="D", linewidth=2.1, color="#ff7f0e", label="Worst-case Bước nhảy +2 (Thực nghiệm)")
ax.plot(digits_list, time_w6, marker="o", linewidth=2.3, color="#d62728", label="Worst-case Bước nhảy +6 (Thực nghiệm)")
ax.plot(digits_list, theory_time_step2, linestyle="--", linewidth=1.6, color="#ff7f0e", alpha=0.85, label=f"Lý thuyết Bước +2: O(√n) [c = {c_step2:.2f}]")
ax.plot(digits_list, theory_time_step6, linestyle="--", linewidth=1.6, color="#9467bd", label=f"Lý thuyết Bước +6: O(√n) [c = {c_step6:.2f}]")

ax.set_yscale("log")
ax.set_xticks(digits_list)
ax.set_title("Đánh giá thời gian thực thi của giải thuật Bước nhảy +2 và Bước nhảy +6 (6k ± 1)", fontweight="bold", pad=12)
ax.set_xlabel("Kích thước đầu vào - Số chữ số thập phân (d ≈ log10(n))")
ax.set_ylabel("Thời gian thực thi trung bình (ns - thang Log)")
ax.legend(loc="upper left", fontsize=8.5, frameon=True, facecolor="white", framealpha=0.92)

plt.tight_layout()
plt.savefig("charts/chart1_execution_time.png")
plt.close()

# ============================================================================
# BIỂU ĐỒ 2: SỐ PHÉP TOÁN CƠ BẢN (%) + ĐƯỜNG LÝ THUYẾT O(√n)
# ============================================================================
div_best   = [float(row["div_best"]) for row in rows]
div_random = [float(row["div_rand6_mean"]) for row in rows]
div_w2     = [float(row["div_worst2"]) for row in rows]
div_w6     = [float(row["div_worst6"]) for row in rows]

theory_div_step2 = [0.50 * math.sqrt(n) for n in n_values]
theory_div_step6 = [(1.0 / 3.0) * math.sqrt(n) for n in n_values]

fig, ax = plt.subplots(figsize=(9.5, 5.4))
ax.plot(digits_list, div_best, marker="s", linewidth=2, color="#2ca02c", label="Best-case (Số chẵn - 1 phép chia)")
ax.plot(digits_list, div_random, marker="^", linewidth=2, color="#1f77b4", label="Random-case (Số ngẫu nhiên - Bước +6)")
ax.plot(digits_list, div_w2, marker="D", linewidth=2.1, color="#ff7f0e", label="Worst-case Bước nhảy +2 (Thực nghiệm)")
ax.plot(digits_list, div_w6, marker="o", linewidth=2.3, color="#d62728", label="Worst-case Bước nhảy +6 (Thực nghiệm)")
ax.plot(digits_list, theory_div_step2, linestyle="--", linewidth=1.6, color="#ff7f0e", alpha=0.85, label="Lý thuyết Bước +2: O(√n) [c = 0.50]")
ax.plot(digits_list, theory_div_step6, linestyle="--", linewidth=1.6, color="#9467bd", label="Lý thuyết Bước +6: O(√n) [c = 0.33]")

ax.set_yscale("log")
ax.set_xticks(digits_list)
ax.set_title("Đánh giá số phép toán cơ bản (%) của Bước nhảy +2 và Bước nhảy +6 (6k ± 1)", fontweight="bold", pad=12)
ax.set_xlabel("Kích thước đầu vào - Số chữ số thập phân (d ≈ log10(n))")
ax.set_ylabel("Số phép chia lấy dư trung bình (lần chia % - thang Log)")
ax.legend(loc="upper left", fontsize=8.5, frameon=True, facecolor="white", framealpha=0.92)

plt.tight_layout()
plt.savefig("charts/chart2_basic_operations.png")
plt.close()

print("[HOAN TAT] Da ve xong 2 bieu do vao thu muc charts/")    