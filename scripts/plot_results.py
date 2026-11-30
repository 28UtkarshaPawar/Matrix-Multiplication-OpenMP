import pandas as pd
import matplotlib.pyplot as plt
import os

# Read benchmark results
df = pd.read_csv("results/benchmark.csv")

os.makedirs("graphs", exist_ok=True)

# Check correctness
if not (df["Correctness"] == "PASS").all():
    raise SystemExit("Correctness check failed!")

# Graph 1: Serial vs Parallel execution time
plt.figure(figsize=(9, 6))

for threads in sorted(df["Threads"].unique()):

    data = df[df["Threads"] == threads]

    plt.plot(
        data["Matrix_Size"],
        data["Parallel_Time"],
        marker="o",
        label=f"OpenMP ({threads} threads)"
    )

# Serial time is common for each matrix size
serial = df.drop_duplicates("Matrix_Size")

plt.plot(
    serial["Matrix_Size"],
    serial["Serial_Time"],
    marker="s",
    linestyle="--",
    label="Serial"
)

plt.xlabel("Matrix Size")
plt.ylabel("Execution Time (seconds)")
plt.title("Serial vs OpenMP Execution Time")
plt.legend()
plt.grid(True)
plt.savefig("graphs/execution_time.png", dpi=300)
plt.close()

# Graph 2: Speedup
plt.figure(figsize=(9, 6))

for threads in sorted(df["Threads"].unique()):

    data = df[df["Threads"] == threads]

    plt.plot(
        data["Matrix_Size"],
        data["Speedup"],
        marker="o",
        label=f"{threads} Threads"
    )

plt.xlabel("Matrix Size")
plt.ylabel("Speedup")
plt.title("OpenMP Speedup Analysis")
plt.legend()
plt.grid(True)
plt.savefig("graphs/speedup.png", dpi=300)
plt.close()

# Graph 3: Parallel efficiency
plt.figure(figsize=(9, 6))

for threads in sorted(df["Threads"].unique()):

    data = df[df["Threads"] == threads]

    plt.plot(
        data["Matrix_Size"],
        data["Efficiency"],
        marker="o",
        label=f"{threads} Threads"
    )

plt.xlabel("Matrix Size")
plt.ylabel("Efficiency (%)")
plt.title("Parallel Efficiency Analysis")
plt.legend()
plt.grid(True)
plt.savefig("graphs/efficiency.png", dpi=300)
plt.close()

print("All graphs generated successfully!")

print("\nGenerated files:")
print("graphs/execution_time.png")
print("graphs/speedup.png")
print("graphs/efficiency.png")
