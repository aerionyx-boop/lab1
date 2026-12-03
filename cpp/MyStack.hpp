#ifndef MYSTACK_HPP
#define MYSTACK_HPP
#include "MyArray.hpp"

using namespace std;

class MyStack : public MyArray {
  public:
    const int &n = size;

    void push(const string &val);
    string pop();
    string peek() const;
    void print() const;
};
#endif
