module lockManager;


import <iostream>;
import <shared_mutex>;
import <mutex>;

void LockManager::registerTable(int tableId) {
    auto [iterator, inserted] = lockTable.try_emplace(tableId);

    if (!inserted) { 
        std::cout << "Table already exists" << std::endl;
    }
}

std::shared_lock<std::shared_mutex> 
LockManager::acquireShared(int tableId) { 
    return std::shared_lock(lockTable.at(tableId));
}

std::unique_lock<std::shared_mutex>
LockManager::acquireExclusive(int tableId) {
    return std::unique_lock(lockTable.at(tableId));
}
