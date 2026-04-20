# Sliding Window Log / Counter Algorithm

The Sliding Window algorithm provides a highly accurate way to rate limit requests by tracking the precise timestamps of arrivals within a moving time window. Unlike Fixed Window algorithms, it does not suffer from "boundary spikes" where a user can send double their allowance by clustering requests at the edges of a window.

## Algorithm Specification

There are two primary implementations:

### 1. Sliding Window Log
*   Each request timestamp is stored in a sorted set or list.
*   Upon arrival of a new request:
    1. Remove all timestamps older than `now - window_size`.
    2. Count the remaining timestamps.
    3. If `count < limit`, add the current timestamp and allow the request. Otherwise, reject.

### 2. Sliding Window Counter (Optimized)
*   Instead of storing every timestamp, the algorithm tracks counts in the current window and the previous window.
*   A weighted sum is used to approximate the count:
    `count = (previous_window_count * (1 - fraction_of_current_window_elapsed)) + current_window_count`

## Example Simulation: API Key Throttling

**Parameters:**
*   **Window Size:** 1 Minute (60 seconds)
*   **Limit:** 5 requests

### Log Implementation Trace

| Time (s) | Arrival | Timestamps in Window (at arrival) | Action |
| :--- | :--- | :--- | :--- |
| 10 | Req 1 | `[]` | ALLOW |
| 20 | Req 2 | `[10]` | ALLOW |
| 25 | Req 3 | `[10, 20]` | ALLOW |
| 45 | Req 4 | `[10, 20, 25]` | ALLOW |
| 55 | Req 5 | `[10, 20, 25, 45]` | ALLOW |
| 65 | Req 6 | `[20, 25, 45, 55]` | ALLOW (Req 1 expired) |
| 75 | Req 7 | `[25, 45, 55, 65]` | ALLOW (Req 2 expired) |
| 80 | Req 8 | `[45, 55, 65, 75]` | ALLOW (Req 3 expired) |

## Analysis

The Sliding Window algorithm ensures that at any given moment, the number of requests in the last 60 seconds never exceeds 5. This provides the smoothest rate limiting experience but requires more memory (for logs) or state tracking (for counters) than simpler windowing methods.
