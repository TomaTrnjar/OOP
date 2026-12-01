#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Account
{
    string owner;
    double balance;
protected:
    void change(double amount)
    {
        balance += amount;
    }
public:
    Account(string o, double b) : owner(o), balance(b)
    {
    }

    virtual ~Account()
    {
    }

    double get_balance() const
    {
        return balance;
    }

    virtual bool withdraw(double amount)
    {
        if (balance - amount < 0)
        {
            return false;
        }
        change(-amount);
        return true;
    }

    virtual void month_end()
    {
    }

    void print() const
    {
        cout << owner << ": " << balance << endl;
    }
};

class SavingsAccount : public Account
{
    double rate;
public:
    SavingsAccount(string o, double b, double r) : Account(o, b), rate(r)
    {
    }

    void month_end() override
    {
        change(get_balance() * rate);
    }
};

class CurrentAccount : public Account
{
    double limit;
public:
    CurrentAccount(string o, double b, double l) : Account(o, b), limit(l)
    {
    }

    bool withdraw(double amount) override
    {
        if (get_balance() - amount < -limit)
        {
            return false;
        }
        change(-amount);
        return true;
    }
};

void end_by_value(Account a)
{
    a.month_end();
}

void end_by_ref(Account& a)
{
    a.month_end();
}

int main()
{
    SavingsAccount ana("Ana", 1000, 0.01);
    CurrentAccount marko("Marko", 100, 500);

    vector<Account*> accounts = {&ana, &marko};

    for (Account* a : accounts)
    {
        cout << a->withdraw(300) << ' ';
    }
    cout << '\n';
    for (Account* a : accounts)
    {
        a->print();
    }

    end_by_value(ana);
    ana.print();
    end_by_ref(ana);
    ana.print();
    return 0;
}
