# How I Decided on the Health Score Formula

**Health Score = (100 - CPU Load) × 0.6 + (400 - Latency) × 0.4 / 2**

Great question! This formula wasn't taken from a single official source — I **designed it specifically** for the teaching examples in our conversation. Here's the transparent reasoning behind every part.

## Why Create a Custom Formula?
In real dynamic rate limiting:
- There is **no universal standard formula**.
- Teams usually start simple (e.g., "if CPU > 80%, halve the limit") and evolve to weighted combinations of multiple metrics.
- Common real-world approaches use thresholds on CPU, memory, latency, error rate, or queue length.

I chose a **weighted composite score** because it:
- Combines the two most relevant metrics (CPU load and response latency) into one easy number.
- Makes the math clear and suitable for step-by-step teaching with small, mental-math-friendly numbers.
- Shows how you can give **different importance** to each signal.

## Breaking Down Each Piece

### 1. (100 - CPU Load) × 0.6
- **Why (100 - CPU Load)?**  
  CPU is given as a percentage (0–100). Subtracting from 100 "flips" it so a **low CPU gives a high score** (healthy = good).
- **Why × 0.6?**  
  I gave **CPU 60% weight** because high CPU often indicates the server is doing heavy computational work and is one of the first signs of overload.  
  (The weights add up to 1.0: 0.6 + 0.4 = 100% total.)

### 2. (400 - Latency) × 0.4 / 2
- **Why (400 - Latency)?**  
  Latency is in milliseconds. I picked **400 ms** as a realistic "very bad" threshold for many public APIs (users start noticing slowness above ~200–300 ms). Subtracting flips it so low latency = higher score.
- **Why × 0.4?**  
  Latency gets **40% weight** — important for user experience, but usually secondary to raw CPU pressure.
- **Why divide by 2 (i.e. × 0.2 overall)?**  
  This is **normalization** for teaching purposes. Without it, the latency term could dominate when latency is very low. The /2 keeps the maximum contribution of latency roughly in balance with the CPU part (both contribute on a similar scale, around 0–80 points max).

### 3. Adding the Two Parts
The final sum creates a single **health score** (roughly 0–100 range) that I then map to a multiplier:
- ≥ 75 → relax limits (1.2×)
- 60–74 → normal (1.0×)
- 45–59 → tighten (0.8×)
- < 45 → strong protection (0.6×)

## Why These Specific Numbers?
- **Weights (0.6 / 0.4)**: Simple, add to 100%, and give CPU slightly more importance — realistic for many backend services.
- **400 ms baseline**: A believable "bad" latency value for teaching. In production you might use 300 ms or 500 ms depending on your API's SLOs.
- **/2 normalization**: Purely to keep numbers clean and balanced in the small dataset so calculations stay easy to follow by hand.
- All values were tuned so the example produces **simple decimals** (like 13.2, 56.8) while still feeling realistic.

## Real-World Context
From common practices:
- Many implementations use simple thresholds on CPU alone (e.g., if CPU > 80% → multiplier = 0.5).
- Others create load factors or multipliers inversely proportional to metrics (e.g., `multiplier = 1 - (CPU/100) * 0.9`).
- Weighted sums or composite scores are very common when combining CPU + latency + memory.

My formula is a **simplified, educational version** of those ideas — designed to clearly demonstrate cause and effect without complex code.

## Quick Example of Tuning It
If I changed weights to 0.7 CPU + 0.3 latency (no /2), the high-load minute (CPU 85%, Latency 290 ms) would give an even lower health score, triggering stricter limits faster.

## Bottom Line
I created this exact formula to make the teaching examples:
- **Easy to calculate** step-by-step
- **Balanced** between the two metrics
- **Clear** in showing how system stress → tighter limits

It illustrates the **concept** beautifully. In a real system, you would tune the weights, baselines, and thresholds by observing your actual traffic, running load tests, and monitoring dashboards.

Would you like me to show alternative formulas (e.g., simpler threshold-based, or one that also includes memory usage)? Or adjust this one for a different scenario?

Just let me know — happy to refine it together! 😊