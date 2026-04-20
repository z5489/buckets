use std::time::{Duration, Instant};
use std::thread;
use std::sync::Mutex;

/**
 * Senior Backend Engineering - Rate Limiting Simulation (Rust)
 * 
 * Demonstrates high-precision monitoring using Instant and thread-safe
 * mutable state management via sync::Mutex.
 */

// Trait defining the behavior for all Rate Limiting algorithms
trait RateLimiter {
    fn allow_request(&self) -> bool;
    fn get_level(&self) -> f64;
}

// Token Bucket Implementation
struct TokenBucket {
    capacity: f64,
    refill_rate: f64,
    state: Mutex<TokenBucketState>,
}

struct TokenBucketState {
    tokens: f64,
    last_refill: Instant,
}

impl TokenBucket {
    fn new(capacity: f64, refill_rate: f64) -> Self {
        TokenBucket {
            capacity,
            refill_rate,
            state: Mutex::new(TokenBucketState {
                tokens: capacity,
                last_refill: Instant::now(),
            }),
        }
    }

    fn refill(&self, state: &mut TokenBucketState) {
        let now = Instant::now();
        let delta = now.duration_since(state.last_refill).as_secs_f64();
        
        // Mathematical Pillar 1: Refill calculation
        let refill_amount = delta * self.refill_rate;
        state.tokens = (state.tokens + refill_amount).min(self.capacity);
        state.last_refill = now;
    }
}

impl RateLimiter for TokenBucket {
    fn allow_request(&self) -> bool {
        let mut state = self.state.lock().expect("Mutex poisoning");
        self.refill(&mut state);
        if state.tokens >= 1.0 {
            state.tokens -= 1.0;
            true
        } else {
            false
        }
    }

    fn get_level(&self) -> f64 {
        let mut state = self.state.lock().expect("Mutex poisoning");
        self.refill(&mut state);
        state.tokens
    }
}

// Leaky Bucket Implementation (Traffic Shaping)
struct LeakyBucket {
    capacity: f64,
    leak_rate: f64,
    state: Mutex<LeakyBucketState>,
}

struct LeakyBucketState {
    water: f64,
    last_leak: Instant,
}

impl LeakyBucket {
    fn new(capacity: f64, leak_rate: f64) -> Self {
        LeakyBucket {
            capacity,
            leak_rate,
            state: Mutex::new(LeakyBucketState {
                water: 0.0,
                last_leak: Instant::now(),
            }),
        }
    }

    fn leak(&self, state: &mut LeakyBucketState) {
        let now = Instant::now();
        let delta = now.duration_since(state.last_leak).as_secs_f64();
        
        let leak_amount = delta * self.leak_rate;
        state.water = (state.water - leak_amount).max(0.0);
        state.last_leak = now;
    }
}

impl RateLimiter for LeakyBucket {
    fn allow_request(&self) -> bool {
        let mut state = self.state.lock().expect("Mutex poisoning");
        self.leak(&mut state);
        if state.water + 1.0 <= self.capacity {
            state.water += 1.0;
            true
        } else {
            false
        }
    }

    fn get_level(&self) -> f64 {
        let mut state = self.state.lock().expect("Mutex poisoning");
        self.leak(&mut state);
        state.water
    }
}

fn main() {
    let capacity = 10.0;
    let rate = 2.0;

    let tb = TokenBucket::new(capacity, rate);
    let lb = LeakyBucket::new(capacity, rate);
    
    let start_time = Instant::now();

    println!("\n{:>10} | {:>8} | {:>10} | {:>10} | {:>10} | {:>10}", 
             "Time (s)", "Req #", "TB Level", "TB Status", "LB Level", "LB Status");
    println!("{}", "-".repeat(75));

    // Simulation loop
    for i in 1..=30 {
        let delay = if i <= 20 { 25 } else { 500 };
        thread::sleep(Duration::from_millis(delay));

        let elapsed = start_time.elapsed().as_secs_f64();
        let tb_ok = tb.allow_request();
        let lb_ok = lb.allow_request();
        
        println!("{:>10.3} | {:>8} | {:>10.3} | {:>10} | {:>10.3} | {:>10}",
                 elapsed,
                 i,
                 tb.get_level(),
                 if tb_ok { "ALLOWED" } else { "DROPPED" },
                 lb.get_level(),
                 if lb_ok { "ALLOWED" } else { "DROPPED" });
    }
}
