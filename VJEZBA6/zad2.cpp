#include <iostream>
#include <string>

using namespace std;

class Ticket {
    string concert;
    int id;
    static int counter;

public:
    // Redoviti konstruktor
    Ticket(const string& concert_name) : concert(concert_name) {
        counter++;
        id = counter;
    }

    // 2. Zabrana kopiranja
    Ticket(const Ticket&) = delete;

    int get_id() const {
        return id;
    }

    static int issued() {
        return counter;
    }
};

int Ticket::counter = 0;

// 3. Funkcija print prima objekt po referenci (da ne zahtijeva kopiranje)
void print(const Ticket& t) {
    cout << "Ulaznica ID: " << t.get_id() << '\n';
}

int main() {
    cout << Ticket::issued() << '\n';
    Ticket t1("Shame, Zagreb");
    Ticket t2("Shame, Zagreb");
    Ticket t3("Viagra Boys, Ljubljana");

    cout << t1.get_id() << ' ' << t2.get_id() << ' ' << t3.get_id() << '\n';

    // Sljedeća linija se više NE PREVODI jer je kopiranje zabranjeno:
    // Ticket t4 = t1; 

    // Poziv funkcije print radi ispravno jer koristimo referencu
    print(t1);

    cout << Ticket::issued() << '\n';
    return 0;
}