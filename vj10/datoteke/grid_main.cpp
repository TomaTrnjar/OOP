// Program za testiranje: zadatak 6
// Klasu Grid<T> i funkciju print napisite iznad funkcije main.
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

int main() {
    Grid<char> map(3, 5, '.');                          // retci, stupci, pocetna vrijednost
    std::cout << map.rows() << 'x' << map.cols() << '\n';
    for (int c = 0; c < map.cols(); ++c)
        map.at(0, c) = '#';
    map.at(2, 4) = 'D';
    print(map);
    std::cout << "zidova: " << map.count_cells('#') << '\n';

    Grid<int> visits(2, 3, 0);
    ++visits.at(1, 2);
    ++visits.at(1, 2);
    ++visits.at(0, 0);
    print(visits);
    std::cout << "neposjecenih: " << visits.count_cells(0) << '\n';
    visits.fill(7);
    print(visits);

    const Grid<int>& view = visits;                     // samo za citanje
    std::cout << view.at(1, 1) << ' ' << std::boolalpha << view.contains(2, 0) << '\n';

    try {
        map.at(3, 0) = '#';
    } catch (const std::out_of_range& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
    try {
        Grid<char> none(0, 4, '.');
    } catch (const std::invalid_argument& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
}

/* Ocekivani ispis:
3x5
# # # # # 
. . . . . 
. . . . D 
zidova: 5
1 0 0 
0 0 2 
neposjecenih: 4
7 7 7 
7 7 7 
7 false
greska: polje izvan mreze
greska: mreza mora imati barem jedno polje
*/
