
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

class Enemy
{
protected:
    string name;
    int health;

public:
    Enemy(string n, int h) : name(n), health(h)
    {
    }

    virtual ~Enemy()
    {
        cout << name << " nestaje" << endl;
    }

    virtual void take_damage(int d)
    {
        health -= d;
    }

    bool is_dead() const
    {
        return health <= 0;
    }

    void print() const
    {
        cout << name << " (" << health << ")" << endl;
    }
};

class Goblin : public Enemy
{
public:
    Goblin() : Enemy("Goblin", 20)
    {
    }
};

class Bat : public Enemy
{
    int hits;

public:
    Bat() : Enemy("Bat", 15), hits(0)
    {
    }

    void take_damage(int d) override
    {
        hits++;

        if (hits % 2 != 0)
        {
            cout << name << " izbjegne udarac" << endl;
        }
        else
        {
            Enemy::take_damage(d);
        }
    }
};

class Ghost : public Enemy
{
public:
    Ghost() : Enemy("Ghost", 30)
    {
    }

    void take_damage(int d) override
    {
        Enemy::take_damage(d / 2);
    }
};

unique_ptr<Enemy> spawn(string type)
{
    if (type == "goblin")
    {
        return make_unique<Goblin>();
    }
    else if (type == "bat")
    {
        return make_unique<Bat>();
    }
    else if (type == "ghost")
    {
        return make_unique<Ghost>();
    }

    throw invalid_argument("nepoznat neprijatelj: " + type);
}

class Level
{
    vector<unique_ptr<Enemy>> enemies;

public:
    void add(unique_ptr<Enemy> e)
    {
        enemies.push_back(move(e));
    }

    int size() const
    {
        return enemies.size();
    }

    void explode(int d)
    {
        for (auto& e : enemies)
        {
            e->take_damage(d);
        }

        remove_dead();
    }

    void remove_dead()
    {
        size_t i = 0;

        while (i < enemies.size())
        {
            if (enemies[i]->is_dead())
            {
                enemies.erase(enemies.begin() + i);
            }
            else
            {
                i++;
            }
        }
    }

    void print() const
    {
        for (const auto& e : enemies)
        {
            e->print();
        }
    }
};

int main()
{
    Level level;
    level.add(spawn("goblin"));
    level.add(spawn("bat"));

    auto ghost = spawn("ghost");
    level.add(move(ghost));
    level.print();

    cout << "--- bomba 12\n";
    level.explode(12);
    level.print();

    cout << "--- bomba 12\n";
    level.explode(12);
    level.print();

    try
    {
        level.add(spawn("dragon"));
    }
    catch (const invalid_argument& e)
    {
        cout << e.what() << '\n';
    }

    cout << "--- kraj\n";
}
