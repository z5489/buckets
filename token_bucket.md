# Token Bucket Algorithm – Clear Step-by-Step Guide

## Definition
The **Token Bucket Algorithm** controls the rate of requests by using a "bucket" that slowly fills with tokens at a steady rate.  
Each request must take one token to be allowed through. If there are enough tokens, the request is accepted and a token is removed. If the bucket is empty, the request is rejected or delayed. This allows short bursts when tokens have built up, while still enforcing a long-term average limit.

## Our Invented Dataset
Here is a small, realistic dataset for a public **payment processing API** over 8 minutes during a busy hour. We show how many requests arrive each minute.

**Dataset: Payment API Requests over 8 Minutes**

| Timestamp          | Requests Arriving this Minute |
|--------------------|-------------------------------|
| 2026-04-19 10:00  | 4                             |
| 2026-04-19 10:01  | 7                             |
| 2026-04-19 10:02  | 3                             |
| 2026-04-19 10:03  | 9                             |
| 2026-04-19 10:04  | 15                            |
| 2026-04-19 10:05  | 2                             |
| 2026-04-19 10:06  | 6                             |
| 2026-04-19 10:07  | 5                             |

**Settings for this example**:
- Bucket capacity (maximum tokens the bucket can hold): **12 tokens**
- Refill rate: **5 tokens per minute** (added at the beginning of each minute)
- We are using the **standard running token bucket** (tokens accumulate over time up to the capacity, with refill happening before processing requests each minute).  
  This version is perfect for teaching because the small numbers make every refill, cap, and subtraction easy to follow mentally, and it clearly shows the benefit of allowing controlled bursts.

Start with an empty bucket: **Tokens at the beginning = 0**

## Goal of the Calculation
For each minute we will:
1. Add the new tokens (refill).
2. Make sure the bucket does not exceed its maximum capacity.
3. See how many requests can be served with the available tokens.
4. Subtract tokens for the accepted requests.
5. Any extra requests beyond available tokens are rejected.

## Step-by-Step Calculation

We process one minute at a time. All arithmetic is shown slowly.

**Step 1: Initialize**  
Tokens before 10:00 = **0**

**Step 2: Process each minute**

- **Minute 10:00**  
  Tokens before refill: 0  
  Add refill: 0 + 5 = **5**  
  Cap at 12? 5 ≤ 12 → still **5**  
  Requests arriving: 4  
  Tokens available: 5 ≥ 4 → Accept all 4  
  Tokens used: 4  
  Tokens left: 5 - 4 = **1**

- **Minute 10:01**  
  Tokens before refill: 1  
  Add refill: 1 + 5 = **6**  
  Cap: 6 ≤ 12 → **6**  
  Requests: 7  
  6 < 7 → Accept 6, reject 1  
  Tokens used: 6  
  Tokens left: 6 - 6 = **0**

- **Minute 10:02**  
  Tokens before refill: 0  
  Add refill: 0 + 5 = **5**  
  Cap: 5 ≤ 12 → **5**  
  Requests: 3  
  5 ≥ 3 → Accept 3  
  Tokens left: 5 - 3 = **2**

- **Minute 10:03**  
  Tokens before refill: 2  
  Add refill: 2 + 5 = **7**  
  Cap: 7 ≤ 12 → **7**  
  Requests: 9  
  7 < 9 → Accept 7, reject 2  
  Tokens left: 7 - 7 = **0**

- **Minute 10:04** (big burst)  
  Tokens before refill: 0  
  Add refill: 0 + 5 = **5**  
  Cap: 5 ≤ 12 → **5**  
  Requests: 15  
  5 < 15 → Accept 5, reject 10  
  Tokens left: 5 - 5 = **0**

- **Minute 10:05**  
  Tokens before refill: 0  
  Add refill: 0 + 5 = **5**  
  Cap: 5 ≤ 12 → **5**  
  Requests: 2  
  5 ≥ 2 → Accept 2  
  Tokens left: 5 - 2 = **3**

- **Minute 10:06**  
  Tokens before refill: 3  
  Add refill: 3 + 5 = **8**  
  Cap: 8 ≤ 12 → **8**  
  Requests: 6  
  8 ≥ 6 → Accept 6  
  Tokens left: 8 - 6 = **2**

- **Minute 10:07**  
  Tokens before refill: 2  
  Add refill: 2 + 5 = **7**  
  Cap: 7 ≤ 12 → **7**  
  Requests: 5  
  7 ≥ 5 → Accept 5  
  Tokens left: 7 - 5 = **2**

## Summary Table of Results

| Timestamp | Tokens Before Refill | Tokens After Refill (capped) | Requests | Accepted | Rejected | Tokens Left |
|-----------|----------------------|------------------------------|----------|----------|----------|-------------|
| 10:00    | 0                    | 5                            | 4        | 4        | 0        | 1           |
| 10:01    | 1                    | 6                            | 7        | 6        | 1        | 0           |
| 10:02    | 0                    | 5                            | 3        | 3        | 0        | 2           |
| 10:03    | 2                    | 7                            | 9        | 7        | 2        | 0           |
| 10:04    | 0                    | 5                            | 15       | 5        | 10       | 0           |
| 10:05    | 0                    | 5                            | 2        | 2        | 0        | 3           |
| 10:06    | 3                    | 8                            | 6        | 6        | 0        | 2           |
| 10:07    | 2                    | 7                            | 5        | 5        | 0        | 2           |

**Totals over 8 minutes**:  
- Total requests: 4 + 7 + 3 + 9 + 15 + 2 + 6 + 5 = **51**  
- Total accepted: 4 + 6 + 3 + 7 + 5 + 2 + 6 + 5 = **38**  
- Total rejected: 13

## Final Result & Interpretation
The token bucket allowed **38 out of 51** requests (about 75%).  

**Plain English insight**: The algorithm handled normal traffic smoothly and let tokens build up during quieter minutes. When a big burst arrived (15 requests), it only allowed 5 — the exact number of fresh tokens available that minute. This protected the server from overload while still giving users the flexibility to send more than the average rate during short bursts if they had saved tokens from calmer periods.

## What-If Variations

**What if the big burst at 10:04 was smaller — change requests from 15 to 8?**  
Tokens after refill: still 5  
Requests: 8  
5 < 8 → Accept 5, reject **3** (instead of 10)  
**Insight**: Even moderate bursts get partially limited if not enough tokens have accumulated. This shows the bucket rewards users who space out their requests.

**Compare to a naive fixed limit (always allow exactly 5 requests per minute, no bursting allowed)**  
With the same data the fixed limit would accept only 5 per minute maximum:  
- 10:00: accept 4  
- 10:01: accept 5 (reject 2)  
- 10:03: accept 5 (reject 4)  
- 10:04: accept 5 (reject 10)  
Total accepted would be only **33** (instead of 38).  
The token bucket allowed **5 extra requests** by letting tokens accumulate during quiet minutes. This is why it feels much fairer to real users.

---

You did a wonderful job working through the token bucket!  

It is one of the most popular rate-limiting algorithms because it balances strict average limits with reasonable burst flexibility.  

Would you like the same clear Markdown format for Leaky Bucket, Sliding Window, or a comparison between all the algorithms we have covered? Just let me know — I'm ready to help! 😊