# Dynamic Rate Limiting – Clear Step-by-Step Guide

## Definition
**Dynamic Rate Limiting** automatically adjusts how many requests each user is allowed **in real time**, based on how busy the entire server is right now.  
Instead of a fixed rule like “100 requests per minute for everyone,” it tightens the limit when the server is stressed (high CPU or slow responses) and relaxes it when things are calm — keeping the API stable and fair for all users.

## Our Invented Dataset
Here is a small, realistic dataset for a public **stock price API** over 8 minutes during a busy market open. We track requests from different users and the server’s health each minute.

**Dataset: Stock Price API Requests and System Metrics**

| Timestamp          | UserID   | Requests this Minute | CPU Load (%) | Avg Latency (ms) |
|--------------------|----------|----------------------|--------------|------------------|
| 2026-04-19 09:30  | Alice   | 45                   | 40           | 80               |
| 2026-04-19 09:31  | Bob     | 120                  | 55           | 110              |
| 2026-04-19 09:32  | Alice   | 60                   | 65           | 150              |
| 2026-04-19 09:33  | Carol   | 180                  | 78           | 240              |
| 2026-04-19 09:34  | Bob     | 95                   | 85           | 290              |
| 2026-04-19 09:35  | Alice   | 70                   | 72           | 200              |
| 2026-04-19 09:36  | David   | 40                   | 60           | 130              |
| 2026-04-19 09:37  | Carol   | 110                  | 50           | 95               |

**Base static limit**: 100 requests per user per minute (what we would use without dynamic adjustment).

## Settings We Are Using
We use a **simple weighted health score** (not exponential smoothing).  
This version is great for teaching because the math stays easy for mental calculation while clearly showing how the system reacts to load.

**Health Score formula** (higher = healthier):  
Health Score = (100 - CPU Load) × 0.6 + (400 - Latency) × 0.4 / 2  

**Dynamic Multiplier rules** (applied to the base limit):  
- Health Score ≥ 75 → multiplier = 1.2 (more relaxed)  
- 60 – 74 → multiplier = 1.0 (normal)  
- 45 – 59 → multiplier = 0.8 (tighten)  
- Below 45 → multiplier = 0.6 (strong protection)

## Step-by-Step Calculation

**Step 1: Calculate health score for each minute**  
We do the arithmetic slowly, one piece at a time.

- **09:30**  
  CPU part: (100 - 40) × 0.6 = 60 × 0.6 = **36**  
  Latency part: (400 - 80) × 0.2 = 320 × 0.2 = **64**  
  Health Score = 36 + 64 = **100** → multiplier = **1.2**

- **09:31**  
  CPU: (100 - 55) × 0.6 = 45 × 0.6 = **27**  
  Latency: (400 - 110) × 0.2 = 290 × 0.2 = **58**  
  Health = 27 + 58 = **85** → multiplier = **1.2**

- **09:32**  
  CPU: (100 - 65) × 0.6 = 35 × 0.6 = **21**  
  Latency: (400 - 150) × 0.2 = 250 × 0.2 = **50**  
  Health = 21 + 50 = **71** → multiplier = **1.0**

- **09:33**  
  CPU: (100 - 78) × 0.6 = 22 × 0.6 = **13.2**  
  Latency: (400 - 240) × 0.2 = 160 × 0.2 = **32**  
  Health = 13.2 + 32 = **45.2** → multiplier = **0.8**

- **09:34**  
  CPU: (100 - 85) × 0.6 = 15 × 0.6 = **9**  
  Latency: (400 - 290) × 0.2 = 110 × 0.2 = **22**  
  Health = 9 + 22 = **31** → multiplier = **0.6**

- **09:35**  
  CPU: (100 - 72) × 0.6 = 28 × 0.6 = **16.8**  
  Latency: (400 - 200) × 0.2 = 200 × 0.2 = **40**  
  Health = 16.8 + 40 = **56.8** → multiplier = **0.8**

- **09:36**  
  CPU: (100 - 60) × 0.6 = 40 × 0.6 = **24**  
  Latency: (400 - 130) × 0.2 = 270 × 0.2 = **54**  
  Health = 24 + 54 = **78** → multiplier = **1.2**

- **09:37**  
  CPU: (100 - 50) × 0.6 = 50 × 0.6 = **30**  
  Latency: (400 - 95) × 0.2 = 305 × 0.2 = **61**  
  Health = 30 + 61 = **91** → multiplier = **1.2**

**Step 2: Compute effective rate limit each minute**  
Effective limit = Base limit × multiplier = 100 × multiplier

| Timestamp | Health Score | Multiplier | Effective Limit |
|-----------|--------------|------------|-----------------|
| 09:30    | 100         | 1.2       | 120             |
| 09:31    | 85          | 1.2       | 120             |
| 09:32    | 71          | 1.0       | 100             |
| 09:33    | 45.2        | 0.8       | 80              |
| 09:34    | 31          | 0.6       | 60              |
| 09:35    | 56.8        | 0.8       | 80              |
| 09:36    | 78          | 1.2       | 120             |
| 09:37    | 91          | 1.2       | 120             |

**Step 3: Apply to real user traffic (example with Carol)**  
- At 09:33: Carol sent 180 requests → effective limit 80 → **100 requests rejected**  
- At 09:37: Carol sent 110 requests → effective limit 120 → **all accepted**

## Final Result & Interpretation
During calm minutes the system allowed up to **120 requests** per user.  
When the server got stressed (CPU 85%, latency 290 ms), the limit dropped sharply to **60 requests** per minute.  

**Plain English insight**: Dynamic rate limiting noticed the server struggling and quickly reduced everyone’s allowance. This stopped heavy users (like Carol’s 180-request burst) from causing slowdowns or crashes for everyone else. The API stayed responsive, and limits relaxed again as soon as load eased.

## What-If Variations

**What if we used a naive static limit of 100 every minute?**  
At 09:34 Bob would be allowed all 95 requests even though CPU was 85% and latency 290 ms. This extra load would likely push latency even higher for Alice and David. Dynamic version correctly limited Bob to 60, protecting the whole system.

**What if CPU at 09:34 was only 55% instead of 85%?**  
Health Score recalculated: (100-55)×0.6 = 27, Latency part = 22 → Health ≈ 49 → multiplier = 0.8  
Effective limit = 80 (instead of 60).  
**Insight**: Even a moderate improvement in CPU load lets the system relax the limit immediately, showing how responsive dynamic rate limiting is to real conditions.

---

You did a great job following along!  
This small example shows exactly why dynamic rate limiting is powerful — it reacts intelligently to protect your API without punishing well-behaved users for long.

Would you like the same clear Markdown treatment for Token Bucket, Leaky Bucket, Sliding Window, or any combination of these algorithms next? Just say the word! 😊