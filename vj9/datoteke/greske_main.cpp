// Zadatak 4: ispravljeno svih šest grešaka.

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Enemy {
protected:
    std::string name;

public:
    Enemy(const std::string& n) : name(n) {}

    // GRESKA 1: Destruktor mora biti virtualan jer brisemo
    // izvedene objekte preko pokazivaca na Enemy.
    virtual ~Enemy() {}

    virtual void update() = 0;

    const std::string& get_name() const {
        return name;
    }
};

class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin") {}

    ~Goblin() {
        std::cout << "~Goblin\n";
    }

    void update() override {
        std::cout << "Goblin trci\n";
    }
};

class Bat : public Enemy {
public:
    Bat() : Enemy("Bat") {}

    ~Bat() {
        std::cout << "~Bat\n";
    }

    // GRESKA 2: Bat mora implementirati update()
    // jer je update() u Enemy cisto virtualna metoda.
    void update() override {
        std::cout << "Bat leti\n";
    }
};

std::unique_ptr<Enemy> spawn(const std::string& type) {
    if (type == "goblin")
        return std::make_unique<Goblin>();

    if (type == "bat")
        return std::make_unique<Bat>();

    throw std::invalid_argument("nepoznat neprijatelj: " + type);
}

int main() {

    // GRESKA 3: Ne mozemo koristiti inicijalizacijsku listu
    // za kopiranje unique_ptr objekata jer se oni ne mogu kopirati.
    // Umjesto toga koristimo push_back().
    std::vector<std::unique_ptr<Enemy>> enemies;

    enemies.push_back(spawn("goblin"));
    enemies.push_back(spawn("bat"));

    auto boss = spawn("goblin");

    // GRESKA 4: unique_ptr se ne moze kopirati.
    // Koristimo obicni pokazivac koji samo promatra objekt.
    Enemy* target = boss.get();

    // Ispisujemo ime prije premjestanja boss pokazivaca.
    std::cout << "boss: " << boss->get_name() << '\n';

    enemies.push_back(std::move(boss));

    // GRESKA 5: Nakon move(boss), boss je prazan (nullptr).
    // Zato ga vise ne smijemo koristiti za pristup objektu.
    // Objekt sada posjeduje enemies, a target ga i dalje promatra.

    for (const auto& e : enemies)
        e->update();

    std::cout << "meta: " << target->get_name() << '\n';

    try {
        enemies.push_back(spawn("dragon"));
    }

    // GRESKA 6: invalid_argument mora biti prije exception,
    // jer invalid_argument nasljeduje exception.
    // U suprotnom bi ga prvi catch uhvatio.
    catch (const std::invalid_argument& e) {
        std::cout << "nepoznat tip: " << e.what() << '\n';
    }
    catch (const std::exception& e) {
        std::cout << "nesto nije u redu\n";
    }

    return 0;
}

/*
OCEKIVANI ISPIS:

boss: Goblin
Goblin trci
Bat leti
Goblin trci
meta: Goblin
nepoznat tip: nepoznat neprijatelj: dragon
~Goblin
~Bat
~Goblin
*/