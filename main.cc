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

struct Record { // deprecated
    std::string name = "bob";
    int value = 0;
    std::mutex mutex;
};

/*
void connection(Record& record, int id) {
    std::cout << "Connection: " << id << " requesting lock\n";

    std::lock_guard lock(record.mutex); // lock guard destructor called at end of scope

    std::cout << "Connection: " << id << " aquired lock\n";

    std::this_thread::sleep_for(std::chrono::seconds(3));
    
    record.value += 10; 

    std::cout << "Connection " << id << " releasing lock\n";
}
*/

// for threads
void readConnection(LockManager& manager, int tableId, int transactionId) {
    manager.acquire(transactionId, tableId, LockMode::Shared); // aquire shared lock

    std::osyncstream(std::cout) // deals with syncronization of file descriptor 2
        << "Transaction " << transactionId
        << " acquired shared lock" << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(3));

    manager.release(transactionId, tableId);
}

void writeConnection(LockManager& manager, int tableId, int transactionId) {
    manager.acquire(transactionId, tableId, LockMode::Exclusive);

    std::osyncstream(std::cout)
        << "Transaction " << transactionId
        << " acquired exclusive lock" << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(3));

    manager.release(transactionId, tableId);
}

int main(int argc, char** argv) {
    
    LockManager manager;

    Table<int> customers{1}; // TODO: implement auto indexing during factory as inline static
    Table<int> products{2};


    // std::thread t1(readConnection, std::ref(manager), customers.getId(), 1);
    // std::thread t2(readConnection, std::ref(manager), customers.getId(), 2);
    

    //std::thread t1(writeConnection, std::ref(manager), customers.getId(), 1);
    //std::thread t2(writeConnection, std::ref(manager), customers.getId(), 2);
    
    // std::thread t1(readConnection, std::ref(manager), customers.getId(), 1);
    // std::thread t2(writeConnection, std::ref(manager), customers.getId(), 2);
    
    //std::thread t1(writeConnection, std::ref(manager), customers.getId(), 1);
    //std::thread t2(writeConnection, std::ref(manager), products.getId(), 2);
    
    /*
    std::thread t1(readConnection, std::ref(manager), customers.getId(), 1);
    std::thread t2(writeConnection, std::ref(manager), customers.getId(), 2);
    */

    std::thread t1(readConnection, std::ref(manager), customers.getId(), 1);
    std::thread t2(readConnection, std::ref(manager), customers.getId(), 2);
    std::thread t3(writeConnection, std::ref(manager), customers.getId(), 3);

    t1.join();
    t2.join();
    t3.join();

    return 0;
}
