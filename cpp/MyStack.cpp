#include "MyStack.hpp"
#include <stdexcept>

using namespace std;

void MyStack::push(const string &val) {
    push_back(val);
}

string MyStack::pop() {
    string v = peek();
    remove_at(size - 1);
    return v;
}

string MyStack::peek() const {
    if (size == 0) {
        throw runtime_error("Stack is empty");
    }
    return data[size - 1];
}

void MyStack::print() const {
    for (int i = size - 1; i >= 0; --i) {
        cout << data[i] << " ";
    }
}
