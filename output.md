# Rate Limiter Simulation Output

Output from running `python rate_limiter_sim.py`:

```text
         Rate Limiter Simulation: Token Bucket vs Leaky Bucket         
+---------------------------------------------------------------------+
| Timestamp | Request # | TB Level | TB Status | LB Level | LB Status |
|-----------+-----------+----------+-----------+----------+-----------|
|  0.015s   |     1     |     9.00 |  ALLOWED  |     1.00 |  ALLOWED  |
|  0.046s   |     2     |     8.06 |  ALLOWED  |     1.94 |  ALLOWED  |
|  0.078s   |     3     |     7.13 |  ALLOWED  |     2.87 |  ALLOWED  |
|  0.093s   |     4     |     6.16 |  ALLOWED  |     3.84 |  ALLOWED  |
|  0.125s   |     5     |     5.22 |  ALLOWED  |     4.78 |  ALLOWED  |
|  0.140s   |     6     |     4.25 |  ALLOWED  |     5.75 |  ALLOWED  |
|  0.171s   |     7     |     3.31 |  ALLOWED  |     6.69 |  ALLOWED  |
|  0.203s   |     8     |     2.38 |  ALLOWED  |     7.62 |  ALLOWED  |
|  0.218s   |     9     |     1.41 |  ALLOWED  |     8.59 |  ALLOWED  |
|  0.250s   |    10     |     0.47 |  ALLOWED  |     9.53 |  ALLOWED  |
|  0.281s   |    11     |     0.53 |  DROPPED  |     9.47 |  DROPPED  |
|  0.296s   |    12     |     0.56 |  DROPPED  |     9.44 |  DROPPED  |
|  0.328s   |    13     |     0.63 |  DROPPED  |     9.37 |  DROPPED  |
|  0.359s   |    14     |     0.69 |  DROPPED  |     9.31 |  DROPPED  |
|  0.375s   |    15     |     0.72 |  DROPPED  |     9.28 |  DROPPED  |
|  0.406s   |    16     |     0.78 |  DROPPED  |     9.22 |  DROPPED  |
|  0.437s   |    17     |     0.84 |  DROPPED  |     9.16 |  DROPPED  |
|  0.453s   |    18     |     0.88 |  DROPPED  |     9.12 |  DROPPED  |
|  0.484s   |    19     |     0.94 |  DROPPED  |     9.06 |  DROPPED  |
|  0.500s   |    20     |     0.97 |  DROPPED  |     9.03 |  DROPPED  |
|  1.000s   |    21     |     0.97 |  ALLOWED  |     9.03 |  ALLOWED  |
|  1.515s   |    22     |     1.00 |  ALLOWED  |     9.00 |  ALLOWED  |
|  2.015s   |    23     |     1.00 |  ALLOWED  |     9.00 |  ALLOWED  |
|  2.515s   |    24     |     1.00 |  ALLOWED  |     9.00 |  ALLOWED  |
|  3.015s   |    25     |     1.00 |  ALLOWED  |     9.00 |  ALLOWED  |
|  3.515s   |    26     |     1.00 |  ALLOWED  |     9.00 |  ALLOWED  |
|  4.015s   |    27     |     1.00 |  ALLOWED  |     9.00 |  ALLOWED  |
|  4.515s   |    28     |     1.00 |  ALLOWED  |     9.00 |  ALLOWED  |
|  5.015s   |    29     |     1.00 |  ALLOWED  |     9.00 |  ALLOWED  |
|  5.515s   |    30     |     1.00 |  ALLOWED  |     9.00 |  ALLOWED  |
+---------------------------------------------------------------------+
```
