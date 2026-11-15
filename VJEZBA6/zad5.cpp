#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Enemy {
    string name;
    int x;
    int y;
    int health;

public:
    // Konstruktor
    Enemy(const string& n, int px, int py)
        : name(n), x(px), y(py), health(100) {
    }

    // Getter metode
    string get_name() const { return name; }
    int get_x() const { return x; }
    int get_y() const { return y; }
    int get_health() const { return health; }

    // Provjera je li neprijatelj živ
    bool is_alive() const {
        return health > 0;
    }

    // Pomicanje neprijatelja
    void move(int dx, int dy) {
        x += dx;
        y += dy;
    }

    // Smanjivanje zdravlja (ne ide ispod 0)
    void take_damage(int d) {
        health -= d;
        if (health < 0) {
            health = 0;
        }
    }
};

class Level {
    int rows;
    int cols;
    vector<Enemy> enemies;

public:
    // Konstruktor levela
    Level(int r, int c) : rows(r), cols(c) {}

    // Dodavanje neprijatelja ako je unutar granica
    bool add(const Enemy& e) {
        if (e.get_x() >= 0 && e.get_x() < cols && e.get_y() >= 0 && e.get_y() < rows) {
            enemies.push_back(e);
            return true;
        }
        return false;
    }

    // Picanje svih neprijatelja za (dx, dy) ako ne izlaze iz granica
    void step(int dx, int dy) {
        for (auto& e : enemies) {
            int new_x = e.get_x() + dx;
            int new_y = e.get_y() + dy;
            if (new_x >= 0 && new_x < cols && new_y >= 0 && new_y < rows) {
                e.move(dx, dy);
            }
        }
    }

    // Ispis svih neprijatelja
    void print() const {
        for (const auto& e : enemies) {
            cout << e.get_name() << " (" << e.get_x() << ", " << e.get_y() << ") " << e.get_health() << '\n';
        }
    }
};

int main()
{
    Level cave(5, 10);
    cave.add(Enemy("Gnome", 1, 1));
    cout << cave.add(Enemy("Troll", 8, 3))
        << cave.add(Enemy("Bat", 12, 2)) << '\n';
    cave.step(1, 1);
    cave.print();
    cave.step(1, 1);
    cave.print();
    return 0;
}