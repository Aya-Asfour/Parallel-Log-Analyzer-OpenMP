# Parallel Log Analyzer using OpenMP

A high-performance parallel text parsing application built in C++17 and OpenMP. This project was developed for the Parallel Processing course at Yarmouk University (Hijjawi Faculty) under the guidance of Dr. Amin Jarrah.

## ⚙️ Implementation Architecture
* **Memory-First Approach:** To avoid disk I/O bottlenecks during the parallel phase, the entire log file is pre-loaded sequentially into a `std::vector`.
* **Race Condition Prevention:** Utilized OpenMP’s `reduction(+:...)` clause to eliminate heavy execution locks while updating global counters (`errorCount`, `warningCount`, `infoCount`) concurrently.
* **Workload Scheduling:** Leveraged a parallelized for loop to distribute log parsing tasks evenly across available CPU cores.

## 📊 Performance & Key Findings
Tested on a dataset of **300,000 log lines** using `std::chrono::high_resolution_clock`:

| Threads | Execution Time (ms) | Speedup Factor | Efficiency (%) |
|---------|---------------------|----------------|----------------|
| 1 (Seq) | 40 ms               | 1.00x          | 100%           |
| 2       | 22 ms               | 1.82x          | 91.0%          |
| 4       | 17 ms               | 2.35x          | 58.7%          |
| 8       | 12 ms               | 3.33x          | 41.6%          |

* **Maximum Speedup:** Achieved **3.33x** maximum gain using 8 threads.
* **Scalability Limits:** The slight drop in efficiency at 8 threads is attributed to Amdahl's Law and the overhead of thread management by the operating system.
