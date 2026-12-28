module lockManager;

import <mutex>;
import <condition_variable>;
import <stdexcept>;


bool LockManager::isCompatible(
    const LockEntry& entry,
    LockMode mode
) const {
    if (entry.holders.empty()) {
        return true;
    }

    if (mode == LockMode::Exclusive) {
        return false;
    }

    for (const auto& [transactionId, heldMode] : entry.holders) {
        if (heldMode == LockMode::Exclusive) {
            return false;
        }
    }

    return true;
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
