#include <cassert>
#include <iostream>
#include <string>

using namespace std;

class RecentlyPlayed {
    string* data;     // pointer na niz stringova na heapu
    int cap;          // kapacitet
    int count;        // broj spremljenih naslova
    int head;         // indeks na koji ide sljede?i upis

public:
    // Konstruktor prima kapacitet i zauzima niz s new[]
    RecentlyPlayed(int capacity) : cap(capacity), count(0), head(0) {
        assert(cap > 0); // kapacitet mora biti ve?i od 0
        data = new string[cap];
    }

    // Destruktor osloba?a niz
    ~RecentlyPlayed() {
        delete[] data;
    }

    // Copy konstruktor (duboko kopiranje - deep copy)
    RecentlyPlayed(const RecentlyPlayed& other)
        : cap(other.cap), count(other.count), head(other.head) {
        data = new string[cap];
        for (int i = 0; i < cap; ++i) {
            data[i] = other.data[i];
        }
    }

    // Metoda play upisuje naslov na sljede?e mjesto i pomi?e indeks u krug
    void play(const string& title) {
        data[head] = title;
        head = (head + 1) % cap;
        if (count < cap) {
            count++;
        }
    }

    // Vra?a broj spremljenih naslova
    int size() const {
        return count;
    }

    // Vra?a kapacitet
    int capacity() const {
        return cap;
    }

    // Vra?a i-ti naslov od najnovijeg (get(0) je zadnja reproducirana pjesma)
    string get(int i) const {
        // Najnovija pjesma je na indeksu: (head - 1 - i + cap) % cap
        int index = (head - 1 - i + cap) % cap;
        return data[index];
    }

    // Ispisuje naslove od najnovijeg prema najstarijem, odvojene zarezom
    void print() const {
        for (int i = 0; i < count; ++i) {
            cout << get(i);
            if (i < count - 1) {
                cout << ", ";
            }
        }
        cout << '\n';
    }
};

int main()
{
    RecentlyPlayed recent(3);
    recent.play("Heroes");
    recent.play("Literary Mind");
    cout << recent.size() << ' ' << recent.capacity() << '\n';
    recent.play("Sports");
    recent.print();
    recent.play("Henry Don't Got Love");      // buffer je pun: prepisuje se najstarija
    recent.print();

    RecentlyPlayed copy = recent;              // copy konstruktor
    recent.play("Guided by Angels");
    recent.print();
    copy.print();
    cout << copy.get(0) << '\n';
    return 0;
}