#include <gtest/gtest.h>
#include <chrono>
#include <random>
#include <iostream>
#include "primeNumbers.hpp"


std::vector<int> generateRandomArray(size_t n, int maxValue = 100000) {
    std::vector<int> arr(n);
    std::mt19937 rng(123);
    std::uniform_int_distribution<int> dist(1, maxValue);
    for (size_t i = 0; i < n; i++)
        arr[i] = dist(rng);
    return arr;
}


TEST(NonPrimeTest, SmallArraysCorrectness) {
    std::vector<int> arr1 = {2, 3, 5, 7};
    std::vector<int> arr2 = {2, 4, 5, 9, 11}; // 4 и 9 непростые

    EXPECT_EQ(countNonPrimeSequential(arr1), 0);
    EXPECT_EQ(countNonPrimeParallel(arr1, 4), 0);

    EXPECT_EQ(countNonPrimeSequential(arr2), 2);
    EXPECT_EQ(countNonPrimeParallel(arr2, 4), 2);
}



TEST(NonPrimeTest, LargeArrayCorrectness) {
    auto arr = generateRandomArray(100000);

    int seq = countNonPrimeSequential(arr);
    int par = countNonPrimeParallel(arr, 8);

    EXPECT_EQ(seq, par);
}


TEST(NonPrimeTest, ParallelSpeedup) {
    auto arr = generateRandomArray(300000);

    auto t1 = std::chrono::high_resolution_clock::now();
    int seq = countNonPrimeSequential(arr);
    auto t2 = std::chrono::high_resolution_clock::now();
    long seqTime = std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();

    auto t3 = std::chrono::high_resolution_clock::now();
    int par = countNonPrimeParallel(arr, 8);
    auto t4 = std::chrono::high_resolution_clock::now();
    long parTime = std::chrono::duration_cast<std::chrono::milliseconds>(t4 - t3).count();

    EXPECT_EQ(seq, par);

    std::cout << "\nПоследовательная версия: " << seqTime << " мс\n";
    std::cout << "Параллельная версия (8 потоков): " << parTime << " мс\n";

    EXPECT_LT(parTime, seqTime);
}


TEST(NonPrimeTest, ThreadsScaling) {
    auto arr = generateRandomArray(200000);

    int seq = countNonPrimeSequential(arr);

    for (int threads : {1, 2, 4, 8, 16, 32}) {
        int par = countNonPrimeParallel(arr, threads);
        EXPECT_EQ(seq, par) << "Разные результаты с " << threads << " потоками";
    }
}


TEST(NonPrimeTest, FindOptimalThreads) {
    auto arr = generateRandomArray(300000);

    long bestTime = LONG_MAX;
    int bestThreads = 1;

    int seq = countNonPrimeSequential(arr);

    std::cout << "\nПроизводительность по количеству потоков:\n";

    for (int threads = 1; threads <= 32; threads *= 2) {
        auto t1 = std::chrono::high_resolution_clock::now();
        int par = countNonPrimeParallel(arr, threads);
        auto t2 = std::chrono::high_resolution_clock::now();

        long time = std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();

        EXPECT_EQ(seq, par);

        std::cout << threads << " потоков: " << time << " мс\n";

        if (time < bestTime) {
            bestTime = time;
            bestThreads = threads;
        }
    }

    std::cout << "Оптимальное количество потоков = " << bestThreads
              << ", время = " << bestTime << " мс\n";

    EXPECT_GE(bestThreads, 1);
}

TEST(NonPrimeTest, ArraySizeAndThreadScaling) {
    std::vector<size_t> sizes = {1000, 10000, 100000, 300000, 1000000};
    std::vector<int> threadCounts = {1, 2, 4, 8, 16, 32};

    for (size_t size : sizes) {
        auto arr = generateRandomArray(size);

        auto tSeq1 = std::chrono::high_resolution_clock::now();
        int seqResult = countNonPrimeSequential(arr);
        auto tSeq2 = std::chrono::high_resolution_clock::now();

        double seqTime =
            std::chrono::duration_cast<std::chrono::milliseconds>(tSeq2 - tSeq1).count();


        std::cout << "\n" << "Размер массива: " << size << "\n";
        std::cout << "Последовательно: " << seqTime << " мс\n";
        std::cout << "Потоки | Время (мс)\n";

        double bestTime = seqTime;
        int bestThreads = 1;

        for (int threads : threadCounts) {
            auto t1 = std::chrono::high_resolution_clock::now();
            int parResult = countNonPrimeParallel(arr, threads);
            auto t2 = std::chrono::high_resolution_clock::now();

            double parTime =
                std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();

            EXPECT_EQ(seqResult, parResult);

            std::cout << threads << "\t | "
                      << parTime << "\n";

            if (parTime < bestTime) {
                bestTime = parTime;
                bestThreads = threads;
            }
        }

        std::cout << "Оптимальное число потоков: "
                  << bestThreads
                  << " ("
                  << bestTime
                  << " мс)\n";
    }
}

