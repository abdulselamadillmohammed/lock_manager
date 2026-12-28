import <iostream>;
import <random>;
import <unordered_set>;
import <cstdint>;

import fastPath;

void runBenchmark(int numLocks, int trials) {
    std::mt19937 generator{42};

    std::uniform_int_distribution<std::uint32_t> distribution{
        16384, 10000000
    };

    long long totalOverflow = 0;
    int transactionsWithOverflow = 0;

    for (int i = 0; i < trials; i++) {
        FastPath fastPath;

        std::unordered_set<std::uint32_t> tableIds;

        int overflow = 0;

        while (static_cast<int>(tableIds.size()) < numLocks) {
            std::uint32_t tableId = distribution(generator);

            if (!tableIds.insert(tableId).second) {
                continue;
            }

            if (!fastPath.acquire(tableId)) {
                overflow++;
            }
        }

        totalOverflow += overflow;

        if (overflow > 0) {
            transactionsWithOverflow++;
        }
    }

    double averageOverflow =
        static_cast<double>(totalOverflow) / trials;

    double overflowRate =
        static_cast<double>(totalOverflow) / (1LL * trials * numLocks) * 100;

    double transactionOverflowRate =
        static_cast<double>(transactionsWithOverflow) / trials * 100;

    std::cout << "Requested locks: " << numLocks << "\n";
    std::cout << "Trials: " << trials << "\n";
    std::cout << "Average overflow: " << averageOverflow << "\n";
    std::cout << "Overflow rate: " << overflowRate << "%\n";
    std::cout << "Transactions with overflow: "
              << transactionOverflowRate << "%\n\n";
}

int main() {
    constexpr int trials = 10000;

    for (int numLocks = 16; numLocks <= 128; numLocks += 16) {
        runBenchmark(numLocks, trials);
    }

    return 0;
}
