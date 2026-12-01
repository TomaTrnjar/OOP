#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Enemy{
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
        cout << name << " " << health << endl;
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
        if (hits % 2 == 0)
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

class Level
{
    vector<Enemy*> enemies;
public:
    Level()
    {
    }

    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;

    ~Level()
    {
        for (Enemy* e : enemies)
        {
            delete e;
        }
    }

    void add(Enemy* e)
    {
        enemies.push_back(e);
    }

    int size() const
    {
        return enemies.size();
    }

    void explode(int d)
    {
        for (Enemy* e : enemies)
        {
            e->take_damage(d);
        }
    }

    void remove_dead()
    {
        size_t i = 0;
        while (i < enemies.size())
        {
            if (enemies[i]->is_dead())
            {
                delete enemies[i];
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
        for (Enemy* e : enemies)
        {
            e->print();
        }
    }
};

int main()
{
    Level cave;
    cave.add(new Goblin);
    cave.add(new Bat);
    cave.add(new Ghost);
    cave.add(new Goblin);
    cout << cave.size() << '\n';

    cave.explode(10);
    cave.print();
    cout << "---\n";
    cave.explode(10);
    cave.print();
    cout << "---\n";
    cave.remove_dead();
    cout << cave.size() << '\n';
    cout << "--- kraj ---\n";
    return 0;
}
