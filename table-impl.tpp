template <typename T>
Table<T>::Table(int id) 
    : tableId{id}
{}

template <typename T>
int Table<T>::getId() const {
    return tableId;
}

template <typename T>
void Table<T>::insert(const T& record) {
    records.push_back(record);
}
