// Program za testiranje: zadatak 1
// Klasu Box<T> napisite iznad strukture Song.
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

using namespace std;

template <typename T>
class Box {
private:
    T value_{};
    bool has_value_ = false;

public:
    Box() = default;

    explicit Box(const T& val) : value_(val), has_value_(true) {}
    explicit Box(T&& val) : value_(move(val)), has_value_(true) {}

    void set(const T& val) {
        value_ = val;
        has_value_ = true;
    }

    void set(T&& val) {
        value_ = move(val);
        has_value_ = true;
    }

    void clear() {
        value_ = T{};
        has_value_ = false;
    }

    bool is_empty() const {
        return !has_value_;
    }

    const T& get() const {
        if (!has_value_) {
            throw logic_error("kutija je prazna");
        }
        return value_;
    }

    T get_or(const T& fallback) const {
        if (!has_value_) {
            return fallback;
        }
        return value_;
    }
};

struct Song {
    string title;
    string artist;
};

ostream& operator<<(ostream& out, const Song& s) {
    return out << s.title << " (" << s.artist << ")";
}

int main() {
    // objekt predstavlja rezultat zadnje partije, prazan dok igrac ne odigra prvu
    Box<int> score;
    cout << boolalpha << score.is_empty() << '\n';
    cout << score.get_or(0) << '\n';
    score.set(120);
    cout << score.is_empty() << ' ' << score.get() << ' ' << score.get_or(0) << '\n';

    // objekt predstavlja pjesmu koja trenutno svira
    Box<Song> current(Song{ "B.Y.O.B.", "SOAD" });
    cout << current.get() << '\n';
    current.set(Song{ "Kalopsia", "QOTSA" });
    cout << current.get() << '\n';
    current.clear();
    cout << current.is_empty() << '\n';
    try {
        cout << current.get() << '\n';
    }
    catch (const logic_error& e) {
        cout << "greska: " << e.what() << '\n';
    }
}