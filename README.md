# M/M/1 Queue Simulation

## Overview

This C program simulates an **M/M/1 queueing system**, which is one of the most fundamental models in queueing theory. It represents a single-server queue (like a bank teller) where both customer arrivals and service times follow exponential distributions.

**M/M/1 Notation:**
- **First M**: Markovian (Poisson) arrivals
- **Second M**: Markovian (exponential) service times
- **1**: Single server

## What This Program Does

The simulation models a realistic queueing system where:
- Customers arrive randomly following an exponential inter-arrival time distribution
- Each customer requires a random service time (also exponentially distributed)
- One server serves customers in FIFO (First-In-First-Out) order
- The program tracks **arrival times** and **wait times** for each customer
- Calculates the **average wait time** across all customers in the simulation period

## Building and Running

### Prerequisites

- GCC compiler (or any C compiler)
- Standard C library (stdlib.h, math.h, time.h)

### Compilation

```bash
gcc -o queue_simulation queue_simulation.c -lm
```

The `-lm` flag is **required** to link the math library (needed for the `log()` function).

### Running the Program

```bash
./queue_simulation
```

### Example Output

```
Total customers: 127
Average wait time: 2.45 minutes
```

## How It Works

### 1. **Exponential Distribution for Inter-Arrival Times**

Customers don't arrive at fixed intervals. Instead, the time between consecutive arrivals follows an **exponential distribution** with parameter `arrival_rate`:

```c
double inter_arrival = exponential(arrival_rate);
current_time += inter_arrival;
```

With `arrival_rate = 2.0`, on average **2 customers arrive per minute**, but the actual inter-arrival times vary randomly.

### 2. **Service Time Generation**

Each customer requires a random service time also following an exponential distribution:

```c
double service_time = exponential(service_rate);
```

With `service_rate = 3.0`, on average **3 customers can be served per minute**.

### 3. **Wait Time Calculation**

The key logic:

```c
double service_start = (current_time > next_available) ? current_time : next_available;
double wait_time = service_start - current_time;
```

- If `current_time > next_available`: Server is idle, customer is served immediately (wait = 0)
- If `current_time ≤ next_available`: Customer waits for the server to become free

### 4. **Tracking and Analysis**

The program stores arrival times and wait times in arrays:

```c
arrival_times[customers] = current_time;
wait_times[customers] = service_start - current_time;
```

Finally, it computes the average:

```c
for (int i = 0; i < customers; i++) {
    avg_wait += wait_times[i];
}
avg_wait = (customers > 0) ? avg_wait / customers : 0;
```

## Parameters You Can Modify

| Parameter | Current Value | Meaning |
|-----------|---------------|---------|
| `arrival_rate` | 2.0 | Average customers arriving per minute |
| `service_rate` | 3.0 | Average customers served per minute (by one server) |
| `simulation_time` | 60.0 | Duration of simulation in minutes |
| Array size | 1000 | Maximum number of customers that can be tracked |

### Modifying Parameters

Edit these lines in `main()`:

```c
double arrival_rate = 2.0;      // Try: 1.0, 1.5, 3.0, etc.
double service_rate = 3.0;      // Must be > arrival_rate for stability
double simulation_time = 60.0;  // Try: 120.0, 480.0 (8 hours), etc.
```

## Understanding the Exponential Distribution

The exponential distribution models the **time until the next event** in a Poisson process:

```c
double exponential(double rate) {
    return -log(1.0 - ((double) rand() / RAND_MAX)) / rate;
}
```

**Why exponential?**
- Real customer arrivals are random and memoryless
- Real service times vary (some customers need more time than others)
- Exponential distribution is the natural model for these phenomena

**Mathematical Formula:**

For rate = λ, the exponential random variable is:

X = -ln(U) / λ

where U is a uniform random number in (0,1).

## Key Queueing Theory Concepts

### Stability Condition

The queue remains stable if and only if:

**arrival_rate < service_rate**

In the code:
```c
// This system is STABLE: 2.0 < 3.0
double arrival_rate = 2.0;
double service_rate = 3.0;
```

If you set `arrival_rate = 4.0` and `service_rate = 3.0`, the queue will grow infinitely!

### Theoretical Performance Metrics

For an M/M/1 queue:

**Utilization (ρ):** ρ = arrival_rate / service_rate

```
ρ = 2.0 / 3.0 = 0.667 (66.7% utilization)
```

**Average Number in Queue:** L_q = ρ² / (1 - ρ)

**Average Wait Time:** W_q = ρ / (service_rate × (1 - ρ))

These formulas let you **predict** performance without simulation!

## Example Scenarios

### Scenario 1: Light Traffic
```c
double arrival_rate = 1.0;    // 1 customer/minute
double service_rate = 5.0;    // 5 customers/minute
```
Expected: Short wait times, server often idle

### Scenario 2: Moderate Traffic
```c
double arrival_rate = 2.5;    // 2.5 customers/minute
double service_rate = 3.5;    // 3.5 customers/minute
```
Expected: Reasonable wait times, server fairly busy

### Scenario 3: Heavy Traffic (Near Saturation)
```c
double arrival_rate = 3.8;    // 3.8 customers/minute
double service_rate = 4.0;    // 4.0 customers/minute
```
Expected: Long wait times, server nearly always busy

### Scenario 4: UNSTABLE (Do NOT Run!)
```c
double arrival_rate = 5.0;    // 5 customers/minute
double service_rate = 3.0;    // 3 customers/minute
```
**This will crash!** Queue grows infinitely, array overflows.

## Output Interpretation

```
Total customers: 127
Average wait time: 2.45 minutes
```

- **Total customers**: How many customers were served during the simulation period
- **Average wait time**: Mean time each customer spent waiting in the queue (not including service time)

**If wait time is close to 0:** Queue is efficient, customers are served immediately

**If wait time is high:** Server is congested, consider adding more servers or improving service speed

## Limitations and Improvements

### Current Limitations

1. **Fixed array size (1000)**: If more than 1000 customers arrive, the program crashes
2. **No standard deviation**: Only calculates mean, not variability
3. **Single server only**: Cannot model multiple tellers
4. **No detailed output**: No per-customer statistics
5. **No theoretical comparison**: Doesn't show how simulation compares to theory

### Suggested Enhancements

1. **Dynamic Memory**
```c
double* wait_times = (double*)malloc(customers * sizeof(double));
```

2. **Calculate More Statistics**
```c
// Add: median, mode, standard deviation
double stddev = calculate_std_dev(wait_times, customers);
```

3. **Multiple Servers (M/M/c queue)**
```c
int num_servers = 2;  // Or more
// Track availability for each server
```

4. **Histogram of Wait Times**
```c
// Create buckets: 0-1 min, 1-2 min, 2-3 min, etc.
```

5. **Export to CSV**
```c
FILE* fp = fopen("results.csv", "w");
fprintf(fp, "arrival_time,wait_time\\n");
// Write all data
fclose(fp);
```

6. **Compare Simulation vs Theory**
```c
double theoretical_wait = rho / (service_rate * (1 - rho));
printf("Simulated wait: %.4f, Theoretical: %.4f\\n", avg_wait, theoretical_wait);
```

## Running Multiple Simulations

To test different parameters:

```bash
# Light traffic
sed 's/double arrival_rate = .*/double arrival_rate = 1.0;/' queue_simulation.c > temp.c
gcc -o light temp.c -lm && ./light

# Heavy traffic
sed 's/double arrival_rate = .*/double arrival_rate = 3.5;/' queue_simulation.c > temp.c
gcc -o heavy temp.c -lm && ./heavy
```

Or modify parameters manually and recompile.

## Real-World Applications

This M/M/1 model applies to many real systems:

- **Bank tellers**: Single window serving customers
- **Call centers**: Single agent handling calls
- **Printer queues**: Single printer with job queue
- **Traffic lights**: Single intersection with arriving cars
- **Emergency rooms**: Single doctor (simplified)
- **Restaurant registers**: Single cashier

## References

- **Queueing Theory**: Classic text by Gross & Harris
- **Little's Law**: L = λW (average queue length = arrival rate × average time)
- **Erlang Formula**: Used in telecommunications
- **Exponential Distribution**: Memoryless property (future is independent of past)

## Troubleshooting

### Program crashes with "Segmentation Fault"
- **Cause**: More than 1000 customers arrived
- **Solution**: Increase array size or use dynamic memory

### Compilation error: "undefined reference to log"
- **Cause**: Missing `-lm` flag
- **Solution**: Compile with `gcc -o queue_simulation queue_simulation.c -lm`

### Average wait time is extremely high
- **Cause**: `arrival_rate >= service_rate` (unstable queue)
- **Solution**: Increase `service_rate` or decrease `arrival_rate`

### Different results each time you run
- **Expected behavior**: Using `srand(time(NULL))` creates different random seeds
- **For reproducible results**: Replace `srand(time(NULL))` with `srand(42)` (fixed seed)

## Mathematical Foundation

### Exponential Distribution PDF

For parameter λ (rate):

f(x) = λ × e^(-λx), where x ≥ 0

Mean = 1/λ

### Inverse Transform Method

To generate exponential random variable from uniform:

U ~ Uniform(0, 1)
X = -ln(U) / λ ~ Exponential(λ)

This is exactly what the `exponential()` function implements!

## Conclusion

This M/M/1 simulation demonstrates how computer simulation can model real queueing systems. By experimenting with different arrival and service rates, you can see how queue performance changes, which is invaluable for system design and optimization.

---

**Author Notes:**
- This is a foundational queueing model for understanding system performance
- Real systems are often more complex (multiple servers, priority customers, etc.)
- Simulation is more flexible than pure mathematical analysis for complex systems
- Use this as a starting point for more sophisticated queueing models
