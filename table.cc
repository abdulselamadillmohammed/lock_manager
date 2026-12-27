export module table;

import <vector>;

export template <typename T>

class Table {
    
    private: 
        int tableId;
        std::vector<T> records;

    public:
        explicit Table(int id);

        int getId() const;

        void insert(const T& record);
};

#include "table-impl.tpp"
