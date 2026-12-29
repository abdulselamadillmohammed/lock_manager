module benchmark;

import <chrono>;
import <vector>;
import <thread>;
import <iostream>;
import <functional>;

import lockManager;



void Benchmark::connection(int transactionId, int iterations) {
    int tableId = transactionId;

    // acquire shared lock *iterations* amount of times
    for (int i = 0; i < iterations; i++) {
        manager.acquire(transactionId, tableId, LockMode::Shared);
        manager.release(transactionId, tableId);
    }
}

// run a bench mark
void Benchmark::run(int numThreads, int iterations) {
    std::vector<std::thread> threads; // hold n threads

    // Nano second level resolution
    // steady_clock has an implementation-defined reference point, commonly related to system uptime.
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now(); // get the current one

    for (int i = 0; i < numThreads; i++) {

        // use emplace instead of push_back since it allows you to not create a wrapper 
        // also gives you a memory optization
        // (function name, obj, **kwargs)
        // NOTE: function name = Pointer to member function 
        threads.emplace_back(&Benchmark::connection, this, i, iterations);
    }

    // collect the threads
    for (std::thread& thread : threads) {
        thread.join();
    }
    
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsed = end - start;

    long long totalOperations = 1LL * numThreads * iterations; // prevent 32-bit integer overflow

    /*
        Def: Throughput = number of operations (transactions or queries) performed per second
    */ 
    double throughput = totalOperations / elapsed.count(); // throughput calculation

    std::cout << "Threads: " << numThreads << "\n";

    std::cout << "Operations: " << totalOperations << "\n"; // intermediate operations
    std::cout << "Elapsed time: " << elapsed.count() << "s\n";

    std::cout << "Throughput: " << throughput << " ops/sec\n\n";
}