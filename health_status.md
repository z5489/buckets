# Health Score Formula Design

The system health score is a composite metric used to drive dynamic rate limiting. It aggregates CPU utilization and response latency into a single normalized value.

## Formula Specification

The health score ($S$) is calculated as follows:

$$S = (100 - CPU) \times 0.6 + \frac{(400 - L) \times 0.4}{2}$$

### Components

1.  **CPU Component ($(100 - CPU) \times 0.6$):**
    *   **Inversion:** The CPU load (0-100%) is subtracted from 100 so that higher scores represent lower load (healthier state).
    *   **Weighting:** CPU is assigned a 0.6 weight, reflecting its primacy as a signal of computational pressure.

2.  **Latency Component ($\frac{(400 - L) \times 0.4}{2}$):**
    *   **Inversion:** Latency ($L$) is subtracted from a 400ms baseline. Latencies exceeding 400ms contribute negatively to the score or are capped at zero for normalization.
    *   **Weighting:** Latency is assigned a 0.4 weight.
    *   **Normalization:** The result is divided by 2 to align the scale with the CPU component, ensuring neither metric disproportionately dominates the composite score.

## Multiplier Mapping

The resulting score $S$ is mapped to a rate-limiting multiplier:

| Health Score ($S$) | Multiplier | Strategy |
| :--- | :--- | :--- |
| $\ge 75$ | 1.2 | Speculative relaxation of limits. |
| $60 - 74$ | 1.0 | Nominal operating capacity. |
| $45 - 59$ | 0.8 | Proactive load shedding. |
| $< 45$ | 0.6 | Aggressive circuit breaking/protection. |

## Implementation Considerations


In production environments, the constants (0.6, 0.4, 400ms) should be tuned based on specific Service Level Objectives (SLOs). For instance, an API with a 100ms P99 latency target would likely reduce the 400ms baseline. Additionally, incorporating exponential moving averages (EMA) for these metrics can prevent jitter in the health score.