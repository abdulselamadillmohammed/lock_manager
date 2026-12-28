module benchmark;

import <chrono>;
import <vector>;
import <thread>;
import <iostream>;
import <functional>;

import lockManager;

void Benchmark::connection(int transactionId, int iterations) {
    int tableId = transactionId;

    for (int i = 0; i < iterations; i++) {
        manager.acquire(transactionId, tableId, LockMode::Shared);
        manager.release(transactionId, tableId);
    }
}
void Benchmark::run(int numThreads, int iterations) {
    std::vector<std::thread> threads;

    std::chrono::steady_clock::time_point start =
        std::chrono::steady_clock::now();

    for (int i = 0; i < numThreads; i++) {
        threads.emplace_back(&Benchmark::connection, this, i, iterations);
    }

    for (std::thread& thread : threads) {
        thread.join();
    }

    std::chrono::steady_clock::time_point end =
        std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsed = end - start;

    long long totalOperations = 1LL * numThreads * iterations;
    double throughput = totalOperations / elapsed.count();

    std::cout << "Threads: " << numThreads << "\n";
    std::cout << "Operations: " << totalOperations << "\n";
    std::cout << "Elapsed time: " << elapsed.count() << "s\n";
    std::cout << "Throughput: " << throughput << " ops/sec\n\n";
}