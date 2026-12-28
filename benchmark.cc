export module benchmark;

import <chrono>;
import <vector>;
import <thread>;
import <iostream>;
import <functional>;

import lockManager;

export class Benchmark {
    
    private:
        LockManager manager;

        /*
            new version of connection
        */
        void connection(int transactionId, int iterations);
    public:
        void run(int numThreads, int iterations);

};
