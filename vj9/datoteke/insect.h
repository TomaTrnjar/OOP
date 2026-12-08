#pragma once
#include <iostream>
#include <string>
#include <cstring>
#include "animal.h"
using namespace std;

class Insect: public Animal{
public:
    int brojNogu() const override{
        return 6;
    }
};
class Cockroach: public Insect{
public:
    string vrsta() const override{
        return "cockroach";
    }

};