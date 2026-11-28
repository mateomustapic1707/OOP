// Vjezba 8, zadatak 4: napisite klase Item, Book, Film, Member i Library iznad main.

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

/*
Odgovori na pitanja:
1. Tko je vlasnik primjeraka?
   Vlasnik primjeraka je funkcija main(), jer su objekti (dune, dune_film, odyssey)
   stvoreni lokalno na stogu u main() i automatski se unistavaju na kraju main().

2. Sto bi se dogodilo kad bi Library u destruktoru napravila delete?
   Doslo bi do nedefiniranog ponasanja (najcesce rusenja programa), jer delete smijes
   pozvati samo na pokazivace dobivene s new, a ovi pokazivaci pokazuju na lokalne
   objekte na stogu u main() koje ce kompajler ionako sam unistiti na kraju main().
*/

class Item {
protected:
    string title;

public:
    explicit Item(const string& title) : title(title) {}
    virtual ~Item() = default;

    const string& get_title() const {
        return title;
    }

    virtual void print() const {
        cout << title;
    }
};

class Book : public Item {
    string author;

public:
    Book(const string& title, const string& author)
        : Item(title), author(author) {
    }

    void print() const override {
        cout << title << " (" << author << ")";
    }
};

class Film : public Item {
    int duration_min;

public:
    Film(const string& title, int duration_min)
        : Item(title), duration_min(duration_min) {
    }

    void print() const override {
        cout << title << " [" << duration_min << " min]";
    }
};

class Member {
    string name;
    vector<Item*> borrowed;

public:
    explicit Member(const string& name) : name(name) {}

    void add_item(Item* item) {
        borrowed.push_back(item);
    }

    bool has_item_at(size_t index) const {
        return index < borrowed.size();
    }

    Item* remove_item_at(size_t index) {
        Item* item = borrowed[index];
        borrowed.erase(borrowed.begin() + static_cast<ptrdiff_t>(index));
        return item;
    }

    void print() const {
        cout << name << ":";
        for (const Item* item : borrowed) {
            cout << ' ';
            item->print();
        }
        cout << '\n';
    }
};

class Library {
    vector<Item*> items;

public:
    void add(Item* item) {
        items.push_back(item);
    }

    bool lend(size_t index, Member& m) {
        if (index >= items.size()) {
            return false;
        }
        Item* item = items[index];
        items.erase(items.begin() + static_cast<ptrdiff_t>(index));
        m.add_item(item);
        return true;
    }

    bool take_back(Member& m, size_t index) {
        if (!m.has_item_at(index)) {
            return false;
        }
        Item* item = m.remove_item_at(index);
        items.push_back(item);
        return true;
    }

    void print() const {
        cout << "knjiznica:";
        for (const Item* item : items) {
            cout << ' ';
            item->print();
        }
        cout << '\n';
    }
};

int main()
{
    Book dune("Dina", "Frank Herbert");
    Film dune_film("Dina", 155);
    Book odyssey("2001: Odiseja u svemiru", "Arthur C. Clarke");

    Library lib;
    lib.add(&dune);
    lib.add(&dune_film);
    lib.add(&odyssey);
    lib.print();

    Member ana("Ana");
    lib.lend(1, ana);
    std::cout << lib.lend(5, ana) << '\n';
    lib.print();
    ana.print();

    lib.take_back(ana, 0);
    lib.print();
    ana.print();
    return 0;
}

/*
Ocekivani ispis:

    knjiznica: Dina (Frank Herbert) Dina [155 min] 2001: Odiseja u svemiru (Arthur C. Clarke)
    0
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke)
    Ana: Dina [155 min]
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke) Dina [155 min]
    Ana:
*/