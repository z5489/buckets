# Token Bucket Algorithm

The Token Bucket algorithm manages request rates by maintaining a "bucket" of tokens that refills at a fixed rate. Each request consumes a token; if the bucket is empty, the request is rejected or queued. This allows for controlled bursts of traffic while maintaining a steady long-term average.

## Algorithm Specification

1.  **Capacity ($C$):** The maximum number of tokens the bucket can hold.
2.  **Refill Rate ($R$):** The number of tokens added to the bucket per unit of time.
3.  **Operation:**
    *   **Refill:** `tokens = min(C, tokens + (refill_rate * time_delta))`
    *   **Consumption:** If `tokens >= 1`, decrement `tokens` and allow request. Otherwise, reject.

## Example Simulation

This example simulates a payment processing API.

**Parameters:**
*   **Capacity:** 12 tokens
*   **Refill Rate:** 5 tokens per minute

| Timestamp | Arrivals | Tokens Before Refill | Tokens After Refill | Accepted | Rejected | Tokens Left |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| 10:00 | 4 | 0 | 5 | 4 | 0 | 1 |
| 10:01 | 7 | 1 | 6 | 6 | 1 | 0 |
| 10:02 | 3 | 0 | 5 | 3 | 0 | 2 |
| 10:03 | 9 | 2 | 7 | 7 | 2 | 0 |
| 10:04 | 15 | 0 | 5 | 5 | 10 | 0 |
| 10:05 | 2 | 0 | 5 | 2 | 0 | 3 |
| 10:06 | 6 | 3 | 8 | 6 | 0 | 2 |
| 10:07 | 5 | 2 | 7 | 5 | 0 | 2 |

### Analysis

*   **Total Requests:** 51
*   **Total Accepted:** 38
*   **Rejection Rate:** ~25%

The Token Bucket allowed the system to handle 38 requests by utilizing accumulated tokens. During quiet periods (e.g., 10:05), it accrued tokens to handle subsequent spikes (e.g., 10:06).

### Comparison: Token Bucket vs. Fixed Limit

A strict fixed limit of 5 requests per minute would have accepted only 33 requests. The Token Bucket's ability to "save" capacity allowed for 5 additional requests to pass during bursts, providing better flexibility for legitimate traffic patterns while still protecting the backend.


Would you like the same clear Markdown format for Leaky Bucket, Sliding Window, or a comparison between all the algorithms we have covered? Just let me know — I'm ready to help! 😊