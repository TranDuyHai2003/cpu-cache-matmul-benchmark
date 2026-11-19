import csv
import sys
from collections import defaultdict
import matplotlib.pyplot as plt

CSV_PATH = "results/matmul_results_v2.csv"

with open(CSV_PATH, newline="") as file:
    rows = list(csv.DictReader(file))

# 1. Lọc: chỉ giữ dòng hợp lệ để đo hiệu năng
selected = [r for r in rows if r["build_type"] == "Release" and r["sanitizer"] == "none"]   

if not selected:
    print(f"No Release rows without sanitizer in {CSV_PATH}")
    sys.exit(1)

# Không được trộn nhiều compiler / bộ cờ trên cùng một biểu đồ
configs = {(r["compiler"], r["cxx_flags"]) for r in selected}
if len(configs) != 1:
    print(f"Mixed configurations, refusing to plot: {configs}")
    sys.exit(1)
compiler, flags = configs.pop()

# 2. Gộp theo n: mỗi n một danh sách các dòng
groups = defaultdict(list)
for r in selected:
    groups[int(r["n"])].append(r)

def mean(values):
    return sum(values) / len(values)

n_values = sorted(groups)
ijk_times = [mean([float(r["ijk_ms"]) for r in groups[n]]) for n in n_values]
ikj_times = [mean([float(r["ikj_ms"]) for r in groups[n]]) for n in n_values]   
speedups  = [mean([float(r["speedup"]) for r in groups[n]]) for n in n_values]  
runs      = [len(groups[n]) for n in n_values]

for n, s, k in zip(n_values, speedups, runs):
    print(f"n={n}: speedup {s:.2f}x (mean of {k} run(s))")

subtitle = f"{compiler}, flags:{flags}"

# 3. Vẽ (giữ phong cách cũ; xticks lấy từ dữ liệu, không gõ cứng)
plt.plot(n_values, ijk_times, marker="o", label="IJK")
plt.plot(n_values, ikj_times, marker="o", label="IKJ")
plt.xlabel("Matrix size (N)")
plt.ylabel("Execution time (ms)")
plt.title(f"Matrix Multiplication: IJK vs IKJ\n{subtitle}")
plt.xticks(n_values)
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("results/execution_time_v2.png", dpi=150)
plt.close()

plt.plot(n_values, speedups, marker="o", label="speedup")
plt.xlabel("Matrix size (N)")
plt.ylabel("Speedup (x)")
plt.title(f"IKJ Speedup over IJK\n{subtitle}")
plt.xticks(n_values)
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("results/speedup_v2.png", dpi=150)
plt.close()