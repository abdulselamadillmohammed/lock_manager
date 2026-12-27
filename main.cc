import <iostream>;
import <thread>;
import <chrono>;
import <mutex>;
import <string>;
import <functional>;

struct Record {
    std::string name = "bob";
    int value = 0;
    std::mutex mutex;
};

void connection(Record& record, int id) {
    std::cout << "Connection: " << id << " requesting lock\n";

    std::lock_guard lock(record.mutex); // lock guard destructor called at end of scope

    std::cout << "Connection: " << id << " aquired lock\n";

    std::this_thread::sleep_for(std::chrono::seconds(3));
    
    record.value += 10; 

    std::cout << "Connection " << id << " releasing lock\n";
}

int main(int argc, char** argv) {
    Record record; 

    std::thread t1(connection, std::ref(record), 1);
    std::thread t2(connection, std::ref(record), 2);

    t1.join();
    t2.join();


    std::cout << "Final value: " << record.value << "\n"; 


    Table<int> numbers{1};

    numbers.insert(10);
    numbers.insert(20);

    std::cout << "Number ID: " << numbers.getId() << "\n";
    
    return 0;
}
