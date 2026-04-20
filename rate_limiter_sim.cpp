#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

using namespace std::chrono;

/**
 * Senior Backend Engineering - Rate Limiting Simulation
 * This code implements Token Bucket and Leaky Bucket algorithms
 * using high-precision steady clocks and thread-safe locking mechanisms.
 */

// Abstract interface for all Rate Limiters
class RateLimiter {
public:
  virtual ~RateLimiter() = default;
  virtual bool allowRequest() = 0;
  virtual double getLevel() = 0;
};

/**
 * Token Bucket Implementation:
 * Tokens refill at rate 'r' up to capacity 'b'.
 * Consumption is 1.0 token per request.
 * Allows immediate bursts.
 */
class TokenBucket : public RateLimiter {
private:
  double capacity;
  double refillRate;
  double tokens;
  steady_clock::time_point lastRefillTime;
  std::mutex mtx;

  void refill() {
    auto now = steady_clock::now();
    duration<double> delta = now - lastRefillTime;

    // Mathematical Pillar 1: The Refill Rate calculation
    // T_avail = min(Capacity, T_old + (t_now - t_last) * r)
    double refillAmount = delta.count() * refillRate;
    tokens = std::min(capacity, tokens + refillAmount);
    lastRefillTime = now;
  }

public:
  TokenBucket(double cap, double rate)
      : capacity(cap), refillRate(rate), tokens(cap),
        lastRefillTime(steady_clock::now()) {}

  bool allowRequest() override {
    std::lock_guard<std::mutex> lock(mtx);
    refill();
    if (tokens >= 1.0) {
      tokens -= 1.0;
      return true;
    }
    return false;
  }

  double getLevel() override {
    std::lock_guard<std::mutex> lock(mtx);
    refill();
    return tokens;
  }
};

/**
 * Leaky Bucket Implementation (Shaping):
 * Bucket has capacity 'b' and leaks at rate 'r'.
 * Requests add to bucket. If overflow, dropped.
 * Forces a smoothed output flow.
 */
class LeakyBucket : public RateLimiter {
private:
  double capacity;
  double leakRate;
  double water;
  steady_clock::time_point lastLeakTime;
  std::mutex mtx;

  void leak() {
    auto now = steady_clock::now();
    duration<double> delta = now - lastLeakTime;

    double leakAmount = delta.count() * leakRate;
    water = std::max(0.0, water - leakAmount);
    lastLeakTime = now;
  }

public:
  LeakyBucket(double cap, double rate)
      : capacity(cap), leakRate(rate), water(0.0),
        lastLeakTime(steady_clock::now()) {}

  bool allowRequest() override {
    std::lock_guard<std::mutex> lock(mtx);
    leak();
    if (water + 1.0 <= capacity) {
      water += 1.0;
      return true;
    }
    return false;
  }

  double getLevel() override {
    std::lock_guard<std::mutex> lock(mtx);
    leak();
    return water;
  }
};

void runSimulation() {
  const double CAPACITY = 10.0;
  const double RATE = 2.0; // 2 requests per second

  TokenBucket tb(CAPACITY, RATE);
  LeakyBucket lb(CAPACITY, RATE);

  auto start_time = steady_clock::now();

  // Table Header
  std::cout << std::fixed << std::setprecision(3);
  std::cout << "\n"
            << std::setw(10) << "Time (s)" << " | " << std::setw(8) << "Req #"
            << " | " << std::setw(10) << "TB Level" << " | " << std::setw(10)
            << "TB Status" << " | " << std::setw(10) << "LB Level" << " | "
            << std::setw(10) << "LB Status" << "\n";
  std::cout << std::string(75, '-') << "\n";

  // Simulate 30 requests: 20 bursts then 10 steady
  for (int i = 1; i <= 30; ++i) {
    int delay_ms = (i <= 20) ? 25 : 500;
    std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));

    auto now = steady_clock::now();
    duration<double> elapsed = now - start_time;

    bool tb_allowed = tb.allowRequest();
    bool lb_allowed = lb.allowRequest();

    std::cout << std::setw(10) << elapsed.count() << " | " << std::setw(8) << i
              << " | " << std::setw(10) << tb.getLevel() << " | "
              << std::setw(10) << (tb_allowed ? "ALLOWED" : "DROPPED") << " | "
              << std::setw(10) << lb.getLevel() << " | " << std::setw(10)
              << (lb_allowed ? "ALLOWED" : "DROPPED") << "\n";
  }
}

int main() {
  std::cout << "Starting C++ Rate Limiter Simulation...\n";
  runSimulation();
  return 0;
}
