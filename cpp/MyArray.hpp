#ifndef MYARRAY_HPP
#define MYARRAY_HPP
#include "Data.hpp"
#include <iostream>

using namespace std;

class MyArray {
  protected:
    string *data;
    int size;
    int capacity;
    void resize(int new_capacity);

  public:
    MyArray();
    MyArray(const MyArray &) = delete;
    MyArray &operator=(const MyArray &) = delete;
    ~MyArray();

    void push_back(const string &val);
    void insert_at(int index, const string &val);
    void remove_at(int index);
    void remove_by_value(const string &val);
    void update_at(int index, const string &val);
    string get(int index) const;
    int length() const;
    void print() const;

    string *get_raw_data() const {
        return data;
    }
    void set_from_array(const string *arr, int count);
};

inline MyArray::MyArray() : data(nullptr), size(0), capacity(0) {
}

inline MyArray::~MyArray() {
    delete[] data;
}

inline void MyArray::resize(int new_capacity) {
    string *new_data = new string[new_capacity];
    for (int i = 0; i < size; ++i) {
        new_data[i] = data[i];
    }
    delete[] data;
    data = new_data;
    capacity = new_capacity;
}

inline void MyArray::push_back(const string &val) {
    if (size == capacity) {
        resize(capacity == 0 ? 2 : capacity * 2);
    }
    data[size++] = val;
}

inline void MyArray::remove_at(int index) {
    if (index < 0 || index >= size) {
        throw out_of_range("Index out of range");
    }
    for (int i = index; i < size - 1; ++i) {
        data[i] = data[i + 1];
    }
    size--;
}

// Interface used by the subsequence task in the second laboratory.
class Array : public MyArray {
  public:
    std::size_t n = 0;

    void append(const string &value) {
        push_back(value);
        n = length();
    }

    string at(std::size_t index) const {
        return get(static_cast<int>(index));
    }

    void erase(std::size_t index) {
        remove_at(static_cast<int>(index));
        n = length();
    }
};
#endif
