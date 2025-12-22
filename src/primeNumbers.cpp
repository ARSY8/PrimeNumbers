#include "primeNumbers.hpp"
#include <thread>
#include <algorithm>


PrimeCounter::PrimeCounter(const std::vector<int>& data)
    : data_(data) {}


bool PrimeCounter::isPrime(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}


int PrimeCounter::countRange(const std::vector<int>& data, size_t start, size_t end) {

    int local = 0;
    for (size_t i = start; i < end; ++i) {
        if (!isPrime(data[i]))
            local++;
    }
    return local;
}


int PrimeCounter::countNonPrimeSequential() const {
    return countRange(data_, 0, data_.size());
}



int PrimeCounter::countNonPrimeParallel(unsigned int numThreads) const {
    if (data_.empty()) return 0;

    if (numThreads == 0)
        numThreads = std::thread::hardware_concurrency();
 
    if (numThreads > data_.size())
        numThreads = data_.size();

    numThreads = std::min<unsigned int>(numThreads, data_.size());

    std::vector<std::future<int>> futures;
    futures.reserve(numThreads);

    size_t chunkSize = (data_.size() + numThreads - 1) / numThreads;

    for (unsigned int i = 0; i < numThreads; ++i) {
        size_t start = i * chunkSize;
        size_t end = std::min(start + chunkSize, data_.size());

        if (start >= end)
            break;

        futures.push_back(std::async( std::launch::async, &PrimeCounter::countRange, std::ref(data_), start, end ));
    }

    int total = 0;
    for (auto& f : futures)
        total += f.get();

    return total;
}