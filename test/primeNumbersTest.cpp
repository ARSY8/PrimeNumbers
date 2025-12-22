#include <gtest/gtest.h>
#include <chrono>
#include <random>
#include <iostream>
#include "primeNumbers.hpp"


std::vector<int> generateRandomArray(size_t n, int maxValue = 100000) {
    std::vector<int> arr(n);
    std::mt19937 rng(123);
    std::uniform_int_distribution<int> dist(1, maxValue);

    for (size_t i = 0; i < n; ++i)
        arr[i] = dist(rng);

    return arr;
}



TEST(PrimeCounterTest, SmallArraysCorrectness) {
    std::vector<int> arr1 = {2, 3, 5, 7};
    std::vector<int> arr2 = {2, 4, 5, 9, 11};

    PrimeCounter c1(arr1);
    PrimeCounter c2(arr2);

    EXPECT_EQ(c1.countNonPrimeSequential(), 0);
    EXPECT_EQ(c1.countNonPrimeParallel(4), 0);

    EXPECT_EQ(c2.countNonPrimeSequential(), 2);
    EXPECT_EQ(c2.countNonPrimeParallel(4), 2);
}


TEST(PrimeCounterTest, LargeArrayCorrectness) {
    auto arr = generateRandomArray(100000);
    PrimeCounter counter(arr);

    int seq = counter.countNonPrimeSequential();
    int par = counter.countNonPrimeParallel(8);

    EXPECT_EQ(seq, par);
}



TEST(PrimeCounterTest, ParallelSpeedup) {
    auto arr = generateRandomArray(300000);
    PrimeCounter counter(arr);

    auto t1 = std::chrono::high_resolution_clock::now();
    int seq = counter.countNonPrimeSequential();
    auto t2 = std::chrono::high_resolution_clock::now();
    long seqTime =
        std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();

    auto t3 = std::chrono::high_resolution_clock::now();
    int par = counter.countNonPrimeParallel(8);
    auto t4 = std::chrono::high_resolution_clock::now();
    long parTime =
        std::chrono::duration_cast<std::chrono::milliseconds>(t4 - t3).count();

    EXPECT_EQ(seq, par);

    std::cout << "\nПоследовательно: " << seqTime << " мс\n";
    std::cout << "Параллельно (8 потоков): " << parTime << " мс\n";
}



TEST(PrimeCounterTest, ThreadsScaling) {
    auto arr = generateRandomArray(200000);
    PrimeCounter counter(arr);

    int seq = counter.countNonPrimeSequential();

    for (int threads : {1, 2, 4, 8, 16, 32}) {
        int par = counter.countNonPrimeParallel(threads);
        EXPECT_EQ(seq, par)
            << "Разные результаты при " << threads << " потоках";
    }
}



TEST(PrimeCounterTest, FindOptimalThreads) {
    auto arr = generateRandomArray(300000);
    PrimeCounter counter(arr);

    int seq = counter.countNonPrimeSequential();

    long bestTime = LONG_MAX;
    int bestThreads = 1;

    std::cout << "\nПроизводительность по числу потоков:\n";

    for (int threads = 1; threads <= 32; threads *= 2) {
        auto t1 = std::chrono::high_resolution_clock::now();
        int par = counter.countNonPrimeParallel(threads);
        auto t2 = std::chrono::high_resolution_clock::now();

        long time =
            std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();

        EXPECT_EQ(seq, par);

        std::cout << threads << " потоков: " << time << " мс\n";

        if (time < bestTime) {
            bestTime = time;
            bestThreads = threads;
        }
    }

    std::cout << "Оптимальное число потоков = "
              << bestThreads
              << ", время = "
              << bestTime << " мс\n";

    EXPECT_GE(bestThreads, 1);
}



TEST(PrimeCounterTest, ArraySizeAndThreadScaling) {
    std::vector<size_t> sizes = {1000, 10000, 100000, 300000, 1000000};
    std::vector<int> threadCounts = {1, 2, 4, 8, 16, 32};

    for (size_t size : sizes) {
        auto arr = generateRandomArray(size);
        PrimeCounter counter(arr);

        auto tSeq1 = std::chrono::high_resolution_clock::now();
        int seqResult = counter.countNonPrimeSequential();
        auto tSeq2 = std::chrono::high_resolution_clock::now();

        double seqTime =
            std::chrono::duration_cast<std::chrono::milliseconds>(tSeq2 - tSeq1).count();

        std::cout << "\nРазмер массива: " << size << "\n";
        std::cout << "Последовательно: " << seqTime << " мс\n";
        std::cout << "Потоки | Время (мс)\n";

        double bestTime = seqTime;
        int bestThreads = 1;

        for (int threads : threadCounts) {
            auto t1 = std::chrono::high_resolution_clock::now();
            int parResult = counter.countNonPrimeParallel(threads);
            auto t2 = std::chrono::high_resolution_clock::now();

            double parTime =
                std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();

            EXPECT_EQ(seqResult, parResult);

            std::cout << threads << "\t | " << parTime << "\n";

            if (parTime < bestTime) {
                bestTime = parTime;
                bestThreads = threads;
            }
        }

        std::cout << "Оптимальное число потоков: "
                  << bestThreads
                  << " (" << bestTime << " мс)\n";
    }
}
