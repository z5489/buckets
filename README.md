# Buckets: Rate Limiting Algorithm Simulations

A collection of rate-limiting algorithm implementations across multiple languages (Rust, Python, C++). This repository demonstrates core traffic control concepts used in high-concurrency backend systems.

## Implemented Algorithms

*   **Token Bucket:** Efficiently handles bursts while maintaining a long-term average rate.
*   **Leaky Bucket:** Shapes traffic into a steady, predictable output flow.
*   **Dynamic Rate Limiting:** Adjusts thresholds in real-time based on system health metrics (CPU, Latency).
*   **Sliding Window:** Provides high-accuracy windowing to prevent boundary spikes.

## Repository Structure

*   `rate_limiter_sim.rs`: Thread-safe Rust implementation using `Mutex` and `Instant`.
*   `rate_limiter_sim.py`: Simulation using Python's `threading` and `rich` for visualization.
*   `rate_limiter_sim.cpp`: High-precision C++11 implementation.
*   `*.md`: Technical specifications and walkthroughs for each algorithm.
*   `health_status.md`: Details on the composite health score formula used in dynamic rate limiting.

## Usage

### Python Simulation
```bash
python rate_limiter_sim.py
```

### Rust Implementation
```bash
rustc rate_limiter_sim.rs
./rate_limiter_sim
```

### C++ Implementation
```bash
g++ -std=c++11 rate_limiter_sim.cpp -o rate_limiter_sim
./rate_limiter_sim
```

## Metrics & Analysis
Detailed simulation results and mathematical justifications can be found in the respective documentation files. For a sample execution log, see `output.md`.
