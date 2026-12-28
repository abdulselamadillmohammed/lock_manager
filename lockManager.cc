export module lockManager;

import <shared_mutex>;
import <mutex>;
import <unordered_map>;

export class LockManager {
    private: 
        std::unordered_map<int, std::shared_mutex> lockTable;

    public:
        void registerTable(int tableId);

        std::shared_lock<std::shared_mutex> acquireShared(int tableId);

        std::unique_lock<std::shared_mutex> acquireExclusive(int tableId);

};
