#include <vector>
#include <thread>
#include <future>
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


int countNonPrimeSequential(const std::vector<int>& arr) {
    int count = 0;
    for (int x : arr) {
        if (!isPrime(x)) count++;
    }
    return count;
}


int countNonPrimeParallel(const std::vector<int>& arr, unsigned int numThreads) {

    if (numThreads == 0) {
        numThreads = std::thread::hardware_concurrency();
    }

    size_t n = arr.size();
    if (n == 0) return 0;

    if (numThreads > n) {
        numThreads = n;
    }

    std::vector<std::future<int>> futures;
    futures.reserve(numThreads);

    size_t chunkSize = (n + numThreads - 1) / numThreads;

    for (unsigned int i = 0; i < numThreads; ++i) {
        size_t start = i * chunkSize;
        size_t end = std::min(start + chunkSize, n);

        if (start >= end)
            break;

        futures.push_back(std::async(std::launch::async, [start, end, &arr]() {
            int localCount = 0;
            for (size_t j = start; j < end; ++j) {
                if (!isPrime(arr[j])) {
                    localCount++;
                }
            }
            return localCount;
        }));
    }

    int total = 0;
    for (auto& f : futures) {
        total += f.get();
    }

    return total;
}
