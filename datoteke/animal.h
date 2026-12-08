#pragma once
#include <iostream>
#include <string>
#include <cstring>
using namespace std;

class Animal{
public:
    virtual int brojNogu() const = 0;
    virtual string vrsta() const = 0;

    virtual ~Animal() = default;


};