export module lockManager;

import <mutex>;
import <unordered_map>;

import <condition_variable>;

export enum class LockMode {
    Shared,
    Exclusive
};

struct LockEntry {
    std::unordered_map<int, LockMode> holders;
    std::condition_variable cv;
};

export class LockManager {
    private:

        std::mutex mutex;
        std::unordered_map<int, LockEntry> lockTable;

        // std::unordered_map<int, std::shared_mutex> lockTable;
        
        bool isCompatible(const LockEntry& entry, LockMode mode) const;

    public: 
        // void registerTable(int tableId);

       // std::shared_lock<std::shared_mutex> acquireShared(int tableId);
       // std::unique_lock<std::shared_mutex> acquireExclusive(int tableId);
        void acquire(int transactionId, int tableId, LockMode mode);
        void release(int transactionId, int tableId);
};
