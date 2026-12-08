#pragma once
#include <iostream>
#include <string>
#include <cstring>
#include "animal.h"
using namespace std;

class Spider: public Animal{
public:
    int brojNogu() const override{
        return 8;
    }
};

class Tarantula: public Spider{
public:
    string vrsta() const override{
        return "tarantula";
    }

};