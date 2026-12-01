#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Notification
{
protected:
    string recipient;
public:
    Notification(const string& r) : recipient(r)
    {
    }

    virtual ~Notification()
    {
        cout << "~Notification\n";
    }

    virtual void send() const
    {
        cout << "obavijest za " << recipient << '\n';
    }
};

class Email : public Notification
{
    string subject;
public:
    Email(const string& r, const string& s) : Notification(r), subject(s)
    {
    }

    ~Email() override
    {
        cout << "~Email\n";
    }

    void send() const override
    {
        cout << "email za " << recipient << ": " << subject << '\n';
    }
};

class Sms : public Notification
{
    string text;
public:
    Sms(const string& r, const string& t) : Notification(r), text(t)
    {
    }

    void send() const override
    {
        cout << "SMS za " << recipient << ": " << text << '\n';
    }
};

void send_twice(const Notification& n)
{
    n.send();
    n.send();
}

int main()
{
    vector<Notification*> inbox;
    inbox.push_back(new Email("Ana", "Kolokvij u petak"));
    inbox.push_back(new Sms("Marko", "Kasnim 10 min"));

    for (Notification* n : inbox)
    {
        n->send();
    }
    cout << "---\n";
    send_twice(*inbox[1]);
    cout << "---\n";

    for (Notification* n : inbox)
    {
        delete n;
    }
    return 0;
}
