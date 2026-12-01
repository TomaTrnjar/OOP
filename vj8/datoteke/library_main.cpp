#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Item
{
protected:
    string title;
public:
    Item(string t) : title(t)
    {
    }

    virtual ~Item()
    {
    }

    virtual void print() const
    {
        cout << title;
    }
};

class Book : public Item
{
    string author;
public:
    Book(string t, string a) : Item(t), author(a)
    {
    }

    void print() const override
    {
        cout << title << " (" << author << ")";
    }
};

class Film : public Item
{
    int minutes;
public:
    Film(string t, int m) : Item(t), minutes(m)
    {
    }

    void print() const override
    {
        cout << title << " [" << minutes << " min]";
    }
};

class Member
{
    string name;
    vector<Item*> items;
public:
    Member(string n) : name(n)
    {
    }

    void receive(Item* item)
    {
        items.push_back(item);
    }

    Item* give(size_t index)
    {
        if (index >= items.size())
        {
            return nullptr;
        }
        Item* item = items[index];
        items.erase(items.begin() + index);
        return item;
    }

    void print() const
    {
        cout << name << ":";
        for (Item* item : items)
        {
            cout << " ";
            item->print();
        }
        cout << endl;
    }
};

class Library
{
    vector<Item*> items;
public:
    void add(Item* item)
    {
        items.push_back(item);
    }

    bool lend(size_t index, Member& member)
    {
        if (index >= items.size())
        {
            return false;
        }
        member.receive(items[index]);
        items.erase(items.begin() + index);
        return true;
    }

    void take_back(Member& member, size_t index)
    {
        Item* item = member.give(index);
        if (item != nullptr)
        {
            items.push_back(item);
        }
    }

    void print() const
    {
        cout << "knjiznica:";
        for (Item* item : items)
        {
            cout << " ";
            item->print();
        }
        cout << endl;
    }
};

int main()
{
    Book dune("Dina", "Frank Herbert");
    Film dune_film("Dina", 155);
    Book odyssey("2001: Odiseja u svemiru", "Arthur C. Clarke");

    Library lib;
    lib.add(&dune);
    lib.add(&dune_film);
    lib.add(&odyssey);
    lib.print();

    Member ana("Ana");
    lib.lend(1, ana);
    cout << lib.lend(5, ana) << '\n';
    lib.print();
    ana.print();

    lib.take_back(ana, 0);
    lib.print();
    ana.print();
    return 0;
}
