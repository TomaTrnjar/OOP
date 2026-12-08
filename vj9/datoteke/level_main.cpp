// Program za testiranje: zadatak 1
// Klase Enemy, Goblin, Bat, Ghost i Level te funkciju spawn napisite iznad funkcije main.
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>


int main() {
    Level level;
    level.add(spawn("goblin"));
    level.add(spawn("bat"));

    auto ghost = spawn("ghost");
    level.add(std::move(ghost));
    level.print();

    std::cout << "--- bomba 12\n";
    level.explode(12);
    level.print();

    std::cout << "--- bomba 12\n";
    level.explode(12);
    level.print();

    try {
        level.add(spawn("dragon"));
    }
    catch (const std::invalid_argument& e) {
        std::cout << e.what() << '\n';
    }

    // Level copy = level;     // ne smije se prevesti

    std::cout << "--- kraj\n";
}

/* Ocekivani ispis:
Goblin (20)
Bat (15)
Ghost (30)
--- bomba 12
Goblin (8)
Bat (15)
Ghost (24)
--- bomba 12
Goblin nestaje
Bat (3)
Ghost (18)
nepoznat neprijatelj: dragon
--- kraj
Bat nestaje
Ghost nestaje
*/
