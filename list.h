#ifndef LIST_H
#define LIST_H

#include <iostream>
#include <stdexcept>

template <typename T>
class List {
private:
    T* data;
    int capacity;
    int size;

    void resize(int new_capacity) {
        T* new_data = new T[new_capacity];
        for (int i = 0; i < size; i++) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }

public:
    List(int initial_capacity = 10) : capacity(initial_capacity > 0 ? initial_capacity : 10), size(0) {
        data = new T[capacity];
    }

    // Copy Constructor
    List(const List& other) : capacity(other.capacity), size(other.size) {
        data = new T[capacity];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    // Assignment Operator
    List& operator=(const List& other) {
        if (this != &other) {
            delete[] data;
            capacity = other.capacity;
            size = other.size;
            data = new T[capacity];
            for (int i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    // Destructor
    ~List() {
        delete[] data;
    }

    void add_item(const T& item) {
        if (size >= capacity) {
            resize(capacity * 2);
        }
        data[size++] = item;
    }

    bool remove_at(int index) {
        if (index < 0 || index >= size) {
            return false;
        }
        for (int i = index; i < size - 1; i++) {
            data[i] = data[i + 1];
        }
        size--;
        return true;
    }

    bool remove_item(const T& item) {
        for (int i = 0; i < size; i++) {
            if (data[i] == item) {
                return remove_at(i);
            }
        }
        return false;
    }

    void clear() {
        size = 0;
    }

    int get_size() const {
        return size;
    }

    int get_capacity() const {
        return capacity;
    }

    T& operator[](int index) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }

    T get_element(int index) const {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }

    bool contains(const T& item) const {
        for (int i = 0; i < size; i++) {
            if (data[i] == item) {
                return true;
            }
        }
        return false;
    }
};

#endif // LIST_H
