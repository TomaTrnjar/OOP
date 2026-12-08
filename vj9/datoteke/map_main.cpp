// Program za testiranje: zadatak 5
// Strukturu Position, enum Tile, klasu Map i funkciju print napisite iznad funkcije main.
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int main() {
    Map map({
        "#######",
        "#.....#",
        "#.###.D",
        "#.....#",
        "#######"
    });

    const Position up{0, -1}, down{0, 1}, left{-1, 0}, right{1, 0};
    Position player{1, 1};
    print(map, player);

    // igrac pokusa napraviti ove korake; u zid ne moze
    std::vector<Position> moves = {up, left, down, down, right, right, right, right, up, right};
    for (Position m : moves) {
        Position next = player + m;
        if (map.is_walkable(next))
            player = next;
    }
    std::cout << "igrac je na (" << player.x << ", " << player.y << ")\n";

    map.set({3, 2}, Tile::Floor);        // srusen zid u sredini
    print(map, player);

    try {
        map.set({7, 2}, Tile::Floor);
    }
    catch (const std::out_of_range& e) {
        std::cout << "greska: " << e.what() << '\n';
    }

    try {
        Map bad({"####", "#..", "####"});
    }
    catch (const std::invalid_argument& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
}

/* Ocekivani ispis:
#######
#@....#
#.###.D
#.....#
#######
igrac je na (6, 2)
#######
#.....#
#.#.#.@
#.....#
#######
greska: pozicija izvan mape
greska: retci mape nisu jednako dugi
*/
