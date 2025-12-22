#pragma once 
#include <vector>
#include <future>


class PrimeCounter{
private:
    const std::vector<int>& data_;

    static bool isPrime(int n);
    static int countRange(const std::vector<int>& data, size_t start, size_t end);

public:
    explicit PrimeCounter(const std::vector<int>& data);

    int countNonPrimeSequential() const;
    int countNonPrimeParallel(unsigned int numThreads) const;

};