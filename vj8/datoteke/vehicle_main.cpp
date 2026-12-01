#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Vehicle
{
protected:
    string name;
    double km;
    double base;
public:
    Vehicle(string n, double k, double b) : name(n), km(k), base(b)
    {
    }

    virtual ~Vehicle()
    {
    }

    virtual double consumption() const
    {
        return base;
    }

    double fuel() const
    {
        return km * consumption() / 100;
    }

    virtual void print() const
    {
        cout << name << ": " << fuel() << " l";
    }
};

class Car : public Vehicle
{
    bool eco;
public:
    Car(string n, double k, double b, bool e) : Vehicle(n, k, b), eco(e)
    {
    }

    double consumption() const override
    {
        if (eco)
        {
            return Vehicle::consumption() * 0.8;
        }
        return Vehicle::consumption();
    }
};

class Truck : public Vehicle
{
    int cargo;
public:
    Truck(string n, double k, double b, int c) : Vehicle(n, k, b), cargo(c)
    {
    }

    double consumption() const override
    {
        return Vehicle::consumption() + 2 * cargo;
    }

    void print() const override
    {
        Vehicle::print();
        cout << " (teret " << cargo << " t)";
    }
};

int main()
{
    Car clio("Clio", 200, 6.0, false);
    Car yaris("Yaris", 200, 6.0, true);
    Truck iveco("Iveco", 300, 20.0, 5);

    vector<Vehicle*> fleet = {&clio, &yaris, &iveco};

    double total = 0;
    for (Vehicle* v : fleet)
    {
        v->print();
        cout << '\n';
        total += v->fuel();
    }
    cout << "ukupno: " << total << " l\n";
    return 0;
}
