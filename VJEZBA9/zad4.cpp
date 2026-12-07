// Zadatak 4: ispravljene sve greske (3 kompajlerske + 3 runtime/logicne).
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
    // GREŠKA (runtime/ponašanje): destruktor nije bio virtual, pa se pri brisanju
    // preko unique_ptr<Enemy> nisu pozivali destruktori izvedenih klasa (~Goblin, ~Bat).
    virtual ~Enemy() {}
    virtual void update() = 0;
    const std::string& get_name() const { return name; }
};

class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin") {}
    ~Goblin() { std::cout << "~Goblin\n"; }
    void update() override { std::cout << "Goblin trci\n"; }
};

class Bat : public Enemy {
public:
    Bat() : Enemy("Bat") {}
    ~Bat() { std::cout << "~Bat\n"; }
    // GREŠKA (kompajler): Bat nije implementirao ?isto virtualnu metodu update()
    // (imao je samo fly()), pa je klasa ostala apstraktna i make_unique<Bat> nije radio.
    void update() override { std::cout << "Bat leti\n"; }
};

std::unique_ptr<Enemy> spawn(const std::string& type) {
    if (type == "goblin") return std::make_unique<Goblin>();
    if (type == "bat") return std::make_unique<Bat>();
    throw std::invalid_argument("nepoznat neprijatelj: " + type);
}

int main() {
    std::vector<std::unique_ptr<Enemy>> enemies = { spawn("goblin"), spawn("bat") };

    auto boss = spawn("goblin");
    // GREŠKA (kompajler): std::unique_ptr se ne može kopirati (`target = boss`).
    // Koristimo sirovi pokaziva? za promatranje objekta u vlasništvu vektora `enemies`.
    Enemy* target = boss.get();

    // GREŠKA (runtime): ispis `boss->get_name()` bio je nakon `std::move(boss)`,
    // kada je `boss` ve? postao `nullptr` (dereferenciranje null pokaziva?a).
    std::cout << "boss: " << boss->get_name() << '\n';
    enemies.push_back(std::move(boss));

    for (const auto& e : enemies)
        e->update();
    std::cout << "meta: " << target->get_name() << '\n';

    try {
        enemies.push_back(spawn("dragon"));
    }
    // GREŠKA (runtime/logika): `catch (const std::exception&)` je bio prvi, pa je
    // hvatao `std::invalid_argument` prije specifi?nijeg `catch`-a ispod njega.
    catch (const std::invalid_argument& e) {
        std::cout << "nepoznat tip: " << e.what() << '\n';
    }
    catch (const std::exception& e) {
        std::cout << "nesto nije u redu\n";
    }
}