# Dynamic Rate Limiting

Dynamic Rate Limiting adjusts ingestion and processing limits in real-time based on system health metrics (e.g., CPU utilization, memory pressure, response latency). This approach ensures system stability during high-load periods while maximizing throughput when resources are available.

## Health Score Formula

A weighted health score is used to determine the system's operational state.

$$S = (100 - CPU) \times 0.6 + \frac{(400 - L) \times 0.4}{2}$$

Where:
*   **$CPU$**: Current CPU utilization percentage (0-100).
*   **$L$**: Average response latency in milliseconds.

### Dynamic Multiplier Rules

| Health Score Range | Multiplier | State |
| :--- | :--- | :--- |
| $\ge 75$ | 1.2 | Healthy / Relaxed |
| $60 - 74$ | 1.0 | Normal |
| $45 - 59$ | 0.8 | Degraded / Throttled |
| $< 45$ | 0.6 | Critical / Aggressive Throttling |

## Example Simulation: Stock Price API

**Configuration:**
*   **Base Limit:** 100 requests per user per minute.

| Timestamp | CPU (%) | Latency (ms) | Health Score | Multiplier | Effective Limit |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 09:30 | 40 | 80 | 100 | 1.2 | 120 |
| 09:31 | 55 | 110 | 85 | 1.2 | 120 |
| 09:32 | 65 | 150 | 71 | 1.0 | 100 |
| 09:33 | 78 | 240 | 45.2 | 0.8 | 80 |
| 09:34 | 85 | 290 | 31 | 0.6 | 60 |
| 09:35 | 72 | 200 | 56.8 | 0.8 | 80 |
| 09:36 | 60 | 130 | 78 | 1.2 | 120 |
| 09:37 | 50 | 95 | 91 | 1.2 | 120 |

### Impact Analysis

*   **Load Shedding:** At 09:33, a user sending 180 requests would be limited to 80, preventing further degradation of the 78% CPU load.
*   **Recovery:** At 09:36, as CPU dropped to 60%, the limit automatically adjusted back to 120, restoring full service capacity.

### Comparison: Static vs. Dynamic

Under a static 100 req/min limit, the system would continue to accept close to full capacity even when latency spikes to 290ms (at 09:34). By dynamically reducing the limit to 60, the system proactively sheds load, allowing the backend to recover faster and maintaining availability for critical operations.