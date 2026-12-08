#pragma once
#include <iostream>
#include <string>
#include <cstring>
using namespace std;

class Animal;

class Counter{
private:
    int total;
public:
    Counter();
    void add(const Animal& animal);
    int total_legs() const;
};