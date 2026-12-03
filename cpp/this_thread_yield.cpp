#include <chrono>
#include <thread>
#include <atomic>
#include <iostream>

std::atomic<bool> stop(false);
std::atomic<long long> counter(0);

void worker() {
  while (!stop) {
    counter.fetch_add(1, std::memory_order_relaxed);
  }
}

int main() {
  std::thread t1(worker);
  std::thread t2(worker);
  auto start = std::chrono::steady_clock::now();
  long long my_loops = 0;
  while (std::chrono::steady_clock::now() - start < std::chrono::seconds(1)) {
    ++my_loops;
    std::this_thread::yield();
  }
  stop = true;
  t1.join();
  t2.join();

  std::cout << "main thread count: " << my_loops << std::endl;
  std::cout << "all count: " << counter.load() << std::endl;
  return 0;
}
