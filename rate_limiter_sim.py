import time
import threading
from abc import ABC, abstractmethod
from rich.console import Console
from rich.table import Table
from rich.live import Live
from rich.progress import Progress, BarColumn, TextColumn

console = Console()

class RateLimiter(ABC):
    @abstractmethod
    def allow_request(self) -> bool:
        pass

    @abstractmethod
    def get_level(self) -> float:
        pass

class TokenBucket(RateLimiter):
    """
    Token Bucket Algorithm:
    - Tokens are added at a fixed rate 'r'.
    - Bucket has a maximum capacity 'b'.
    - Each request consumes 1 token.
    - Allows bursts up to capacity 'b'.
    """
    def __init__(self, capacity: float, refill_rate: float):
        self.capacity = capacity
        self.refill_rate = refill_rate
        self.tokens = capacity
        self.last_refill_time = time.monotonic()
        self._lock = threading.Lock()

    def _refill(self):
        now = time.monotonic()
        delta = now - self.last_refill_time
        # Mathematical Pillar 1: The Refill Rate calculation
        refill_amount = delta * self.refill_rate
        self.tokens = min(self.capacity, self.tokens + refill_amount)
        self.last_refill_time = now

    def allow_request(self) -> bool:
        with self._lock:
            self._refill()
            if self.tokens >= 1:
                self.tokens -= 1
                return True
            return False

    def get_level(self) -> float:
        self._refill()
        return self.tokens

class LeakyBucket(RateLimiter):
    """
    Leaky Bucket Algorithm (Traffic Shaping/Queue version):
    - Requests enter a bucket.
    - Bucket "leaks" at a constant rate 'r'.
    - If bucket is full, request is dropped.
    - Ensures smooth output flow.
    """
    def __init__(self, capacity: float, leak_rate: float):
        self.capacity = capacity
        self.leak_rate = leak_rate
        self.water = 0.0
        self.last_leak_time = time.monotonic()
        self._lock = threading.Lock()

    def _leak(self):
        now = time.monotonic()
        delta = now - self.last_leak_time
        leak_amount = delta * self.leak_rate
        self.water = max(0.0, self.water - leak_amount)
        self.last_leak_time = now

    def allow_request(self) -> bool:
        with self._lock:
            self._leak()
            if self.water + 1 <= self.capacity:
                self.water += 1
                return True
            return False

    def get_level(self) -> float:
        self._leak()
        return self.water

def run_simulation():
    # Configuration
    CAPACITY = 10
    RATE = 2.0  # 2 requests per second
    
    tb = TokenBucket(CAPACITY, RATE)
    lb = LeakyBucket(CAPACITY, RATE)
    
    table = Table(title="Rate Limiter Simulation: Token Bucket vs Leaky Bucket")
    table.add_column("Timestamp", justify="center")
    table.add_column("Request #", justify="center")
    table.add_column("TB Level", justify="right")
    table.add_column("TB Status", justify="center")
    table.add_column("LB Level", justify="right")
    table.add_column("LB Status", justify="center")

    start_time = time.monotonic()
    
    requests = []
    # Phase 1: Bursty Traffic (20 requests in 0.5s)
    for i in range(20):
        requests.append((i + 1, 0.025)) # 20 * 0.025 = 0.5s
    
    # Phase 2: Steady Traffic (10 requests at 0.5s intervals)
    for i in range(20, 30):
        requests.append((i + 1, 0.5))

    with Live(table, refresh_per_second=10):
        for req_id, delay in requests:
            time.sleep(delay)
            
            now = time.monotonic() - start_time
            timestamp = f"{now:.3f}s"
            
            tb_allowed = tb.allow_request()
            lb_allowed = lb.allow_request()
            
            tb_status = "[green]ALLOWED[/]" if tb_allowed else "[red]DROPPED[/]"
            lb_status = "[green]ALLOWED[/]" if lb_allowed else "[red]DROPPED[/]"
            
            table.add_row(
                timestamp,
                str(req_id),
                f"{tb.get_level():.2f}",
                tb_status,
                f"{lb.get_level():.2f}",
                lb_status
            )

if __name__ == "__main__":
    run_simulation()
