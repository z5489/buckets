# Leaky Bucket Algorithm – Clear Step-by-Step Guide

## Definition
The **Leaky Bucket Algorithm** smooths out incoming traffic like a bucket with a small hole at the bottom.  
Requests pour into the top (sometimes in big bursts), but they leak out (get processed) at a **constant steady rate**. The bucket has a fixed maximum size. If new requests arrive when the bucket is already full, the extra requests are rejected. This enforces a predictable, smooth output rate no matter how bursty the input gets.

## Our Invented Dataset
Here is a small, realistic dataset for a **video streaming API** (e.g., handling upload or transcoding requests) over 8 minutes.

**Dataset: Video Streaming API Requests over 8 Minutes**

| Timestamp          | Requests Arriving this Minute |
|--------------------|-------------------------------|
| 2026-04-19 11:00  | 2                             |
| 2026-04-19 11:01  | 4                             |
| 2026-04-19 11:02  | 1                             |
| 2026-04-19 11:03  | 7                             |
| 2026-04-19 11:04  | 11                            |
| 2026-04-19 11:05  | 3                             |
| 2026-04-19 11:06  | 5                             |
| 2026-04-19 11:07  | 2                             |

**Settings for this example**:
- Bucket capacity (maximum requests the bucket can hold): **10**
- Leak rate (constant processing rate): **3 requests per minute** (we leak at the end of each minute for easy teaching)
- We are using the **standard discrete leaky bucket** (simple per-minute steps with a fixed leak amount).  
  This version is perfect here because the small numbers make every addition, capacity check, and leak step easy to follow mentally, and it clearly demonstrates the smoothing effect.

Start with an empty bucket: **Bucket level at the beginning = 0**

## Goal of the Calculation
For each minute we will:
1. Add the new arriving requests to the current bucket level.
2. If the total exceeds the bucket capacity, reject the overflow.
3. Then leak (process) up to the fixed rate from whatever is left in the bucket.
4. Record the ending bucket level for the next minute.

This keeps the processed output very steady at roughly 3 requests per minute.

## Step-by-Step Calculation

We go minute by minute. All arithmetic is shown slowly.

**Step 1: Initialize**  
Bucket level before 11:00 = **0**

**Step 2: Process each minute**

- **Minute 11:00**  
  Bucket before arrivals: 0  
  Add arrivals: 0 + 2 = **2**  
  Capacity check: 2 ≤ 10 → no rejection  
  Accepted this minute: 2  
  Leak (process): min(2, 3) = **2**  
  Bucket after leak: 2 - 2 = **0**

- **Minute 11:01**  
  Bucket before: 0  
  Add: 0 + 4 = **4**  
  Capacity: 4 ≤ 10 → Accepted: 4  
  Leak: min(4, 3) = **3**  
  Bucket after: 4 - 3 = **1**

- **Minute 11:02**  
  Bucket before: 1  
  Add: 1 + 1 = **2**  
  Capacity ok → Accepted: 1  
  Leak: min(2, 3) = **2**  
  Bucket after: 2 - 2 = **0**

- **Minute 11:03**  
  Bucket before: 0  
  Add: 0 + 7 = **7**  
  Capacity ok → Accepted: 7  
  Leak: min(7, 3) = **3**  
  Bucket after: 7 - 3 = **4**

- **Minute 11:04** (heavy burst)  
  Bucket before: 4  
  Add: 4 + 11 = **15**  
  Capacity check: 15 > 10 → Reject **5**, keep 10  
  Accepted added: 6 (after carrying over 4)  
  Leak: min(10, 3) = **3**  
  Bucket after: 10 - 3 = **7**

- **Minute 11:05**  
  Bucket before: 7  
  Add: 7 + 3 = **10**  
  Capacity ok → Accepted: 3  
  Leak: min(10, 3) = **3**  
  Bucket after: 10 - 3 = **7**

- **Minute 11:06**  
  Bucket before: 7  
  Add: 7 + 5 = **12**  
  Capacity check: 12 > 10 → Reject **2**, keep 10  
  Accepted added: 3  
  Leak: min(10, 3) = **3**  
  Bucket after: 10 - 3 = **7**

- **Minute 11:07**  
  Bucket before: 7  
  Add: 7 + 2 = **9**  
  Capacity ok → Accepted: 2  
  Leak: min(9, 3) = **3**  
  Bucket after: 9 - 3 = **6**

## Summary Table of Results

| Timestamp | Bucket Before | Requests Arriving | Total Before Leak | Rejected | Accepted (Added) | Leaked (Processed) | Bucket After |
|-----------|---------------|-------------------|-------------------|----------|------------------|--------------------|--------------|
| 11:00    | 0             | 2                 | 2                 | 0        | 2                | 2                  | 0            |
| 11:01    | 0             | 4                 | 4                 | 0        | 4                | 3                  | 1            |
| 11:02    | 1             | 1                 | 2                 | 0        | 1                | 2                  | 0            |
| 11:03    | 0             | 7                 | 7                 | 0        | 7                | 3                  | 4            |
| 11:04    | 4             | 11                | 15                | 5        | 6                | 3                  | 7            |
| 11:05    | 7             | 3                 | 10                | 0        | 3                | 3                  | 7            |
| 11:06    | 7             | 5                 | 12                | 2        | 3                | 3                  | 7            |
| 11:07    | 7             | 2                 | 9                 | 0        | 2                | 3                  | 6            |

**Totals over 8 minutes**:  
- Total requests arrived: 2+4+1+7+11+3+5+2 = **35**  
- Total rejected: **7**  
- Total processed (leaked): 2+3+2+3+3+3+3+3 = **22**  
- Ending bucket level: **6** (still waiting to be processed later)

## Final Result & Interpretation
The leaky bucket processed requests at a very steady **3 per minute** after the initial minutes, even though arrivals spiked to 11 in one minute. Only **7 requests** were dropped in total.  

**Plain English insight**: The algorithm successfully smoothed the traffic. The server never had to handle more than 3 requests in any single minute, keeping the load predictable and preventing sudden overloads. The bucket absorbed the bursts by temporarily queuing requests (up to its capacity of 10) and slowly releasing them at a constant rate.

## What-If Variations

**What if the burst at 11:04 was even bigger — change requests from 11 to 14?**  
Bucket before: 4  
Add: 4 + 14 = 18  
Reject: 18 - 10 = **8** (instead of 5)  
Leak still 3, bucket after still 7  
**Insight**: Larger spikes cause more immediate rejections because the bucket fills up faster. This shows the hard capacity limit protects the system but drops more traffic during extreme bursts.

**Compare to a naive fixed per-minute limit (always allow max 3 requests immediately, no queuing)**  
With the same data:  
- 11:03: accept 3, reject 4  
- 11:04: accept 3, reject 8  
- 11:06: accept 3, reject 2  
Total rejected would be much higher (at least 4 + 8 + 2 = 14 instead of 7).  
The leaky bucket rejected **far fewer requests** by using its small buffer to queue and smooth the traffic. This is why leaky bucket is excellent when you need constant, predictable performance.

---

You did a fantastic job following the leaky bucket!  

It is the “smoother” cousin of the token bucket — perfect for systems that need steady output, like streaming, notifications, or background job processors.

Would you like the same clear Markdown format for Sliding Window next, or a side-by-side comparison of all four algorithms we’ve covered (Dynamic, Token Bucket, Leaky Bucket, Sliding Window)? Just say the word — I’m here to help! 😊