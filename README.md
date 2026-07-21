# Parallel Spatio-Temporal Data Cube Query Engine

A C++ implementation of a **parallel Spatio-Temporal Data Cube Query Engine** that performs **OLAP Dice operations** on a synthetic precipitation dataset. The project utilizes **multithreading (std::thread)** to accelerate query processing and statistical analysis by distributing the workload across multiple CPU cores.

---

# Table of Contents

- Overview
- Features
- Dataset Description
- Project Structure
- Parallel Dice Operation
- Parallel Statistical Operations
- Program Workflow
- Optimization Techniques
- Time Complexity
- Compilation
- Running the Program
- Sample Execution
- Future Improvements
- Applications

---

# Overview

Online Analytical Processing (OLAP) enables efficient multidimensional analysis of large datasets. This project demonstrates a **parallel implementation of the Dice operation** on a synthetic spatio-temporal precipitation data cube.

Unlike a sequential implementation, this project divides the dataset among multiple threads using **static partitioning**, allowing simultaneous filtering and statistical computation.

---

# Features

## Synthetic Data Cube Generation

The program generates a multidimensional precipitation dataset at runtime.

### Dimensions

- Latitude
- Longitude
- Time
  - Day
  - Month
  - Year
  - Hour

### Measure

- Precipitation (mm)

---

## Parallel Dice Query

Supports filtering using multiple dimensions simultaneously.

### Latitude

- No Filter
- Exact Value
- Range

### Longitude

- No Filter
- Exact Value
- Range

### Time

- No Filter
- Exact Time
- Time Range

### Custom Time Filters

Users may independently filter by:

- Day
- Month
- Year
- Hour

Multiple filters can be combined in a single query.

---

## Parallel Statistical Operations

After filtering, the following statistical operations are available:

- Sum
- Mean
- Minimum
- Maximum
- Range
- Variance
- Standard Deviation
- Coefficient of Variation

These operations are computed only on the filtered records.

---

# Dataset Description

The synthetic cube contains **297,600 records**.

## Dimensions

| Dimension | Values |
|------------|---------|
| Latitude | 1 – 20 |
| Longitude | 1 – 20 |
| Day | 1 – 31 |
| Month | 3 |
| Year | 2024 |
| Hour | 0 – 23 |

## Measure

| Measure | Range |
|----------|-------|
| Precipitation | 0 – 100 mm |

Total Records

```
20 × 20 × 31 × 24 = 297,600
```

---

# Project Structure

```
Parallel-SpatioTemporal-Dice/
│
├── dataset.h
├── dice.h
├── statistics.h
├── main.cpp
└── README.md
```

---

# Data Structures

## Time

```cpp
struct Time
{
    int day;
    int month;
    int year;
    int hour;
};
```

## Record

```cpp
struct Record
{
    float latitude;
    float longitude;
    Time time;
    double precipitation;
};
```

## DiceQuery

Stores all query parameters including:

- Latitude
- Longitude
- Exact Time
- Time Range
- Custom Time Filters

---

# Parallel Dice Operation

The project implements the Dice operation using **static partitioning**.

## Working

1. Determine the number of available CPU threads.
2. Divide the dataset into nearly equal-sized partitions.
3. Launch one worker thread for each partition.
4. Each thread filters its assigned records independently.
5. Store matching records in a thread-local buffer.
6. Merge all local buffers to produce the final result.

Workflow:

```
Entire Dataset
        │
        ▼
Static Partitioning
        │
 ┌──────┼──────┐
 ▼      ▼      ▼
Thread1 Thread2 Thread3 ...
 │       │       │
Local   Local   Local
Buffer  Buffer  Buffer
 └──────┼──────┘
        ▼
 Merge Results
        ▼
Filtered Dataset
```

---

# Parallel Statistical Operations

The statistical functions also use multithreading.

Each operation follows the same reduction strategy:

```
Filtered Dataset
        │
        ▼
Partition Dataset
        │
 ┌──────┼──────┐
 ▼      ▼      ▼
Thread1 Thread2 Thread3
 │       │       │
Partial Partial Partial
Result  Result  Result
 └──────┼──────┘
        ▼
Combine Results
        ▼
Final Statistic
```

Parallelized operations include:

- Sum
- Minimum
- Maximum
- Variance

The remaining statistics reuse these functions.

---

# Optimization Techniques

## Static Partitioning

The dataset is divided equally among worker threads using ceiling division.

Benefits:

- Balanced workload
- No duplicated work
- Good scalability

---

## Thread-Local Buffers

Each worker thread stores matching records in its own local vector.

Advantages:

- Lock-free processing
- No mutex overhead
- Reduced contention
- Faster execution

---

## Parallel Reduction

Statistical operations compute partial results independently before combining them into the final answer.

Benefits:

- Efficient CPU utilization
- Reduced execution time for large datasets

---

## Automatic Thread Selection

The program automatically determines the number of available processor cores using:

```cpp
thread::hardware_concurrency()
```

If unavailable, it defaults to four threads.

---

## Early Pruning

Records that fail any filter are immediately discarded.

```cpp
if(!match)
    continue;
```

This avoids unnecessary comparisons during query processing.

---

## Efficient Time Comparison

Time values are converted into a sortable integer:

```
YYYYMMDDHH
```

Example:

```
2024-03-15 12

↓

2024031512
```

This simplifies equality and range comparisons.

---

# Program Workflow

```
Generate Data Cube
        │
        ▼
Take User Filters
        │
        ▼
Parallel Dice Operation
        │
        ▼
Generate Filtered Records
        │
        ▼
Display Matching Records
        │
        ▼
Choose Statistical Operation
        │
        ▼
Parallel Statistical Computation
        │
        ▼
Display Result
```

---

# Time Complexity

Let

- **N** = Total number of records
- **P** = Number of processor threads
- **M** = Number of filtered records

## Dataset Generation

```
O(N)
```

---

## Parallel Dice

```
O(N / P)
```

per thread

Overall work remains **O(N)**, but execution time decreases with increasing processor cores.

---

## Parallel Statistics

| Operation | Parallel Complexity |
|------------|---------------------|
| Sum | O(M / P) |
| Mean | O(M / P) |
| Minimum | O(M / P) |
| Maximum | O(M / P) |
| Range | O(M / P) |
| Variance | O(M / P) |
| Standard Deviation | O(M / P) |
| Coefficient of Variation | O(M / P) |

---

# Compilation

Compile using:

```bash
g++ -std=c++17 main.cpp -o cube
```

For systems requiring explicit thread support:

```bash
g++ -std=c++17 main.cpp -pthread -o cube
```

---

# Running

Linux/macOS

```bash
./cube
```

Windows

```bash
cube.exe
```

---

# Sample Execution

```
Total Records : 297600

Using 8 Threads

Latitude Filter
1. No Filter
2. Exact Value
3. Range

Longitude Filter
1. No Filter
2. Exact Value
3. Range

Time Filter
1. No Filter
2. Exact Time
3. Time Range
4. Custom Time Filter
```

Output

```
Matching Records : 1488

Mean = 49.82
```

---

# Applications

- OLAP Systems
- Weather Data Analysis
- Climate Research
- Spatial Databases
- Decision Support Systems
- Parallel Data Processing
- Educational Demonstration of Multithreading

---

# Future Improvements

- Slice Operation
- Roll-up
- Drill-down
- Pivot
- Dynamic Partitioning
- Prefix-Sum Based Result Merging
- Distributed Query Processing
- GPU Acceleration (CUDA/OpenCL)
- Real Meteorological Dataset Support
- CSV/NetCDF Data Loading
- Graphical User Interface (GUI)

---

# Author

Developed as a C++ project demonstrating **parallel OLAP Dice operations** and **parallel statistical analysis** on a synthetic spatio-temporal precipitation data cube using **multithreading (std::thread)**.
