// Zadatak 3: prije pokretanja napisite sto ce program ispisati.
#include <iostream>
#include <stdexcept>
#include <string>

class Trace {
    std::string name;
public:
    Trace(const std::string& n) : name(n) { std::cout << "+" << name << ' '; }
    ~Trace() { std::cout << "-" << name << ' '; }
};

void load_enemies() {
    Trace c("c");
    throw std::out_of_range("nema neprijatelja");
    std::cout << "load_enemies kraj ";
}

void load_map() {
    Trace b("b");
    load_enemies();
    std::cout << "load_map kraj ";
}

void load_level() {
    Trace a("a");
    try {
        load_map();
    }
    catch (const std::invalid_argument& e) {
        std::cout << "| load_level: " << e.what() << ' ';
    }
    std::cout << "load_level kraj ";
}

int main() {
    try {
        load_level();
    }
    catch (const std::logic_error& e) {
        std::cout << "| main logic_error: " << e.what() << ' ';
    }
    catch (const std::exception& e) {
        std::cout << "| main exception: " << e.what() << ' ';
    }
    std::cout << "| kraj\n";
}
// +a +b +c -c -b -a | main logic_error: nema neprijatelja | kraj

//Zamjena std::out_of_range s std::invalid_argument
// +a +b +c -c -b -a | load_level: nema neprijatelja load_level kraj | kraj

//Zamjena std::out_of_range s std::runtime_error
//+a +b +c -c -b -a | main exception: nema neprijatelja | kraj