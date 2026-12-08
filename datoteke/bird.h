#pragma once
#include <iostream>
#include <string>
#include <cstring>
#include "animal.h"
using namespace std;

class Bird: public Animal{
public:
    int brojNogu() const override{
        return 2;
    }
};

class Sparrow: public Bird{
public:
    string vrsta() const override{
        return "sparrow";
    }

};