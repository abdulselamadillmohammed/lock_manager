import <iostream>;
import <thread>;
import <chrono>;
import <mutex>;
import <shared_mutex>;
import <string>;
import <functional>;
import <syncstream>;

import lockManager;
import table;

import benchmark;

// struct Record { // deprecated
//     std::string name = "bob";
//     int value = 0;
//     std::mutex mutex;
// };

// NOTE: deprecated
void readConnection(LockManager& manager, int tableId, int transactionId) {
    manager.acquire(transactionId, tableId, LockMode::Shared); // aquire shared lock

    std::osyncstream(std::cout) // deals with syncronization of file descriptor 2
        << "Transaction " << transactionId
        << " acquired shared lock" << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(3));

    manager.release(transactionId, tableId);
}

// NOTE: deprecated
void writeConnection(LockManager& manager, int tableId, int transactionId) {
    manager.acquire(transactionId, tableId, LockMode::Exclusive);

    std::osyncstream(std::cout)
        << "Transaction " << transactionId
        << " acquired exclusive lock" << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(3));

    manager.release(transactionId, tableId);
}

int main(int argc, char** argv) {
    
    // LockManager manager;

    // Table<int> customers{1}; // TODO: implement auto indexing during factory as inline static
    // Table<int> products{2};

    // std::thread t1(readConnection, std::ref(manager), customers.getId(), 1);
    // std::thread t2(readConnection, std::ref(manager), customers.getId(), 2);
    // std::thread t3(writeConnection, std::ref(manager), customers.getId(), 3);

    // t1.join();
    // t2.join();
    // t3.join();


    // benchmark object
    Benchmark benchmark;

    // benchmark.run(Threads, NumIterations);
    benchmark.run(1, 100000);
    benchmark.run(2, 100000);
    benchmark.run(4, 100000);
    benchmark.run(8, 100000);
    benchmark.run(16, 100000);
    benchmark.run(32, 100000);

    return 0;
}
