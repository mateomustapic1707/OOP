#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

class Enemy {
protected:
	string name;
	int hp;

public:
	Enemy(const string& name, int hp) : name(name), hp(hp) {}
	virtual ~Enemy() = default;

	bool is_alive() const { return hp > 0; }
	const string& get_name() const { return name; }
	int get_hp() const { return hp; }

	virtual void take_damage(int dmg) {
		if (dmg < 0) return;
		hp -= dmg;
		if (hp < 0) hp = 0;
	}

	virtual void print(ostream& os) const {
		os << name << " (HP: " << hp << ")";
	}
};

class Goblin : public Enemy {
public:
	Goblin(const string& name = "Goblin", int hp = 50) : Enemy(name, hp) {}
};

class Bat : public Enemy {
	int hits_seen = 0;

public:
	Bat(const string& name = "Bat", int hp = 30) : Enemy(name, hp) {}

	// Bat izbjegne svaki neparni udarac (1., 3., 5. ...)
	void take_damage(int dmg) override {
		if (dmg < 0) return;
		++hits_seen;
		if (hits_seen % 2 == 1) {
			return;
		}
		Enemy::take_damage(dmg);
	}
};

class Ghost : public Enemy {
public:
	Ghost(const string& name = "Ghost", int hp = 40) : Enemy(name, hp) {}
};

ostream& operator<<(ostream& os, const Enemy& e) {
	e.print(os);
	return os;
}

class Level {
	// ISPRAVLJENO: umjesto vector<Enemy*> (sirovi pokazivaci), sada koristimo unique_ptr<Enemy>
	// pa je Level automatski vlasnik svih neprijatelja bez rucnog delete.
	vector<unique_ptr<Enemy>> enemies;

public:
	Level() = default;
	// ISPRAVLJENO: nema rucnog destruktora ni delete; unique_ptr automatski oslobadja memoriju.
	// Kopiranje je automatski onemoguceno jer unique_ptr nije kopirabilan (moze samo move).

	// ISPRAVLJENO: spawn stvara neprijatelja preko make_unique (bez 'new') i vraca unique_ptr<Enemy>,
	// a za nepoznati tip baca std::invalid_argument.
	static unique_ptr<Enemy> spawn(const string& type) {
		if (type == "goblin") {
			return make_unique<Goblin>("Goblin", 50);
		}
		if (type == "bat") {
			return make_unique<Bat>("Bat", 30);
		}
		if (type == "ghost") {
			return make_unique<Ghost>("Ghost", 40);
		}
		throw invalid_argument("Nepoznata vrsta neprijatelja: " + type);
	}

	Level& operator+=(unique_ptr<Enemy> enemy) {
		if (enemy != nullptr) {
			// ISPRAVLJENO: unique_ptr se ne kopira nego premjesta (std::move).
			enemies.push_back(move(enemy));
		}
		return *this;
	}

	size_t size() const {
		return enemies.size();
	}

	Enemy* operator[](size_t idx) {
		return enemies.at(idx).get();
	}

	const Enemy* operator[](size_t idx) const {
		return enemies.at(idx).get();
	}

	// ISPRAVLJENO: svakom neprijatelju zadaje udarac d i uklanja mrtve (one kojima je hp <= 0)
	// iz vektora; brisanjem elementa iz vector<unique_ptr<Enemy>> automatski se poziva delete.
	void explode(int d) {
		for (auto& e : enemies) {
			if (e) {
				e->take_damage(d);
			}
		}

		vector<unique_ptr<Enemy>> alive;
		alive.reserve(enemies.size());
		for (auto& e : enemies) {
			if (e && e->is_alive()) {
				alive.push_back(move(e));
			}
		}
		enemies = move(alive);
	}
};

int main() {
	Level lvl;
	lvl += Level::spawn("goblin");
	lvl += Level::spawn("bat");
	lvl += Level::spawn("ghost");

	lvl.explode(25);

	cout << "Preostalo neprijatelja: " << lvl.size() << '\n';
	for (size_t i = 0; i < lvl.size(); ++i) {
		cout << *lvl[i] << '\n';
	}

	return 0;
}

