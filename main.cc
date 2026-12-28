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

struct Record {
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

void readConnection(LockManager& manager, int tableId, int connectionId) {
    std::shared_lock<std::shared_mutex> lock = manager.acquireShared(tableId); // since we want to prevent writes
   
    std::osyncstream(std::cout) << "Connection: " << connectionId << " acquired shared lock\n";
    
    std::this_thread::sleep_for(std::chrono::seconds(3));
}

void writeConnection(LockManager& manager, int tableId, int connectionId) {
    std::unique_lock<std::shared_mutex> lock = manager.acquireExclusive(tableId); 

    std::osyncstream(std::cout) << "Connection: " << connectionId << " acquired unique lock" << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(3));
}


int main(int argc, char** argv) {
    
    LockManager manager;

    Table<int> customers{1}; // TODO: implement auto indexing during factory as inline static
    Table<int> products{2};

    manager.registerTable(customers.getId());
    manager.registerTable(products.getId());

    // std::thread t1(readConnection, std::ref(manager), customers.getId(), 1);
    // std::thread t2(readConnection, std::ref(manager), customers.getId(), 2);
    

    //std::thread t1(writeConnection, std::ref(manager), customers.getId(), 1);
    //std::thread t2(writeConnection, std::ref(manager), customers.getId(), 2);
    
    // std::thread t1(readConnection, std::ref(manager), customers.getId(), 1);
    // std::thread t2(writeConnection, std::ref(manager), customers.getId(), 2);
    
    std::thread t1(writeConnection, std::ref(manager), customers.getId(), 1);
    std::thread t2(writeConnection, std::ref(manager), products.getId(), 2);
    t1.join();
    t2.join();


    return 0;
}
