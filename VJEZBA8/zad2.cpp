#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Enemy {
	string name;
	int hp;
public:
	Enemy(const string& name, int hp) : name(name), hp(hp) {}

	virtual ~Enemy() {
		cout << name << "nestaje\n"
	}
	virtual void take_damage(int d) {
		hp -= d;
		if (hp < 0) {
			hp = 0;
		}
	}
	bool is_dead() const {
		return hp <= 0;
	}
	virtual void print() const {
		cout << name << ' ' << hp << "\n";
	}
};

class Goblin : public Enemy {
	Goblin() :Enemy("Goblin", 20) {}
};

class Bat : public Enemy {
	int hits = 0;
public:
	Bat() : Enemy("Bat", 15) {}
	void take_damage(int d) override {
		++hits;
		if (hits % 2 == 0) {
			cout << "Bat izbjegava udarac\n";
			return;
		}
		Enemy::take_damage(d);
	}
};

class Ghost : public Enemy {
public:
	Ghost() :Enemy("Ghost",30) {}
	void take_damage(int d) override {
		Enemy::take_damage / 2;
	}
};

class Level {
	vector<Enemy*> enemies;
public:
	Level() = default;
	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;
	~Level() {
		for (Enemy * e : enemies) {
			delete e;
		}
	}
	void add(Enemy* e) {
		enemies.push_back(e);
	}
	size_t size() const {
		return enemies.size();
	}
	void explode(int d) {
		for (Enemy e : enemies) {
			e->take_damage(d);
		}
	}
	void print() const {
		for (const Enemy* e : enemies) {
			e->print();
		}
	}
	void remove_dead() {
		for (Enemy *e : enemies) {
			if (e->is_dead()) {
				delete e;
			}
		}
		enemies.erase(remove_if(enemies.begin(), enemies.end(), [](Enemy *e) {
			return e->is_dead();
		}), enemies.end());
	}
};


int main()
{
	Level cave;
	cave.add(new Goblin);            // od sada je cave vlasnik neprijatelja
	cave.add(new Bat);
	cave.add(new Ghost);
	cave.add(new Goblin);
	std::cout << cave.size() << '\n';

	cave.explode(10);                // bomba pogodi sve neprijatelje
	cave.print();
	std::cout << "---\n";
	cave.explode(10);
	cave.print();
	std::cout << "---\n";
	cave.remove_dead();
	std::cout << cave.size() << '\n';
	std::cout << "--- kraj ---\n";
	return 0;                        // destruktor klase Level brise preostale neprijatelje
}