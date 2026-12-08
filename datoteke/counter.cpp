#include "counter.h"
#include "animal.h"
#include <iostream>
using namespace std;

Counter::Counter() {
    total = 0;
}

void Counter::add(const Animal& animal) {
    cout << "dodan: " << animal.vrsta() << endl;
    total += animal.brojNogu();
}

int Counter::total_legs() const {
    return total;
}