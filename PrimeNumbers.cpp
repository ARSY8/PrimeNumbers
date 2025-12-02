#include <vector>
#include <thread>
#include <atomic>
#include <iostream>
#include <algorithm>


bool isPrime(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}


bool hasNonPrimeSequential(const std::vector<int>& arr) {
    for (int num : arr) {
        if (!isPrime(num)) return true;
    }
    return false;
}


void checkRange(const std::vector<int>& arr, int start, int end, std::atomic<bool>& found) {
    for (int i = start; i < end && !found; ++i) {
        if (!isPrime(arr[i])) {
            found = true;
            return;
        }
    }
}


bool hasNonPrimeParallel(const std::vector<int>& arr) {
    const int numThreads = std::thread::hardware_concurrency();
    std::vector<std::thread> threads;
    std::atomic<bool> found(false);
    int n = arr.size();
    int chunk = (n + numThreads - 1) / numThreads;

    for (int t = 0; t < numThreads; ++t) {
        int start = t * chunk;
        int end = std::min(start + chunk, n);
        threads.emplace_back(checkRange, std::ref(arr), start, end, std::ref(found));
    }

    for (auto& th : threads) th.join();
    return found;
}

int main() {
    std::vector<int> numbers = { 2, 3, 5, 7, 8, 11 };

    
    if (hasNonPrimeSequential(numbers)) {
        std::cout << "Последовательная: Есть непростое число\n";
    }
    else {
        std::cout << "Последовательная: Все числа простые\n";
    }

   
    if (hasNonPrimeParallel(numbers)) {
        std::cout << "Параллельная: Есть непростое число\n";
    }
    else {
        std::cout << "Параллельная: Все числа простые\n";
    }
}
