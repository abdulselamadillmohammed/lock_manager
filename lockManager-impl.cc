module lockManager;

import <mutex>;
import <condition_variable>;
import <stdexcept>;


bool LockManager::isCompatible(const LockEntry& entry, LockMode mode) const {
    if (entry.holders.empty()) {
        return true;
    }

    if (mode == LockMode::Exclusive) { // can't acquire lock while thread needs atomic
        return false;
    }
    
    // for all the transcations which have a request for a lock
    for (const auto& [transactionId, heldMode] : entry.holders) {

        if (heldMode == LockMode::Exclusive) {
            return false;
        }
    }

    return true;
}

void LockManager::acquire(int transactionId, int tableId, LockMode mode) {
    std::unique_lock<std::mutex> lock{mutex}; // acquire an excluse lock on the lock manager

    LockEntry& entry = lockTable[tableId]; // get the table

    if (entry.holders.contains(transactionId)) { // throw if thread already holds the lock
        throw std::logic_error("Transaction already holds lock");
    }

    entry.cv.wait(lock, [&]() {
        return isCompatible(entry, mode);
    });

    entry.holders.emplace(transactionId, mode);
}

void LockManager::release(int transactionId, int tableId) {
    std::unique_lock<std::mutex> lock{mutex};

    LockEntry& entry = lockTable.at(tableId);

    if (entry.holders.erase(transactionId) == 0) { // simultaneous opperation
        throw std::logic_error("Transaction does not hold lock");
    }
    // TODO: Deal with thundering heard problem
    entry.cv.notify_all(); // observer pattern (technically monitor)
}

/*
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
*/
