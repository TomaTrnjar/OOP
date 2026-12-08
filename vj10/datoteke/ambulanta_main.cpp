// Program za testiranje: zadatak 3
// Strukturu Patient i klasu Clinic napisite iznad funkcije print.
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>

void print(const Patient& p) {
    std::cout << "pregled: " << p.name << " (" << p.urgency << ")\n";
}

int main() {
    Clinic clinic;
    clinic.arrive("Ana");
    clinic.arrive("Marko");
    clinic.arrive_urgent("Ivo", 3);                     // ime, hitnost
    clinic.arrive("Petra");
    clinic.arrive_urgent("Lucija", 5);
    std::cout << "ceka: " << clinic.waiting() << '\n';

    print(clinic.next());
    print(clinic.next());
    clinic.arrive_urgent("Tomislav", 4);
    while (clinic.waiting() > 0)
        print(clinic.next());

    try {
        clinic.next();
    } catch (const std::logic_error& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
}

/* Ocekivani ispis:
ceka: 5
pregled: Lucija (5)
pregled: Ivo (3)
pregled: Tomislav (4)
pregled: Ana (0)
pregled: Marko (0)
pregled: Petra (0)
greska: nitko ne ceka
*/
