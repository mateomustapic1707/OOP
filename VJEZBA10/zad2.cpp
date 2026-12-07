// Program za testiranje: zadatak 2
// Klasa MinMax<T> s metodama add, min i max definiranima izvan klase.
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

template <typename T>
class MinMax {
private:
    T min_val_{};
    T max_val_{};
    bool has_value_ = false;

public:
    void add(const T& x);
    const T& min() const;
    const T& max() const;
};

template <typename T>
void MinMax<T>::add(const T& x) {
    if (!has_value_) {
        min_val_ = x;
        max_val_ = x;
        has_value_ = true;
        return;
    }
    if (x < min_val_) {
        min_val_ = x;
    }
    if (max_val_ < x) {
        max_val_ = x;
    }
}

template <typename T>
const T& MinMax<T>::min() const {
    if (!has_value_) {
        throw logic_error("nema dodanih vrijednosti");
    }
    return min_val_;
}

template <typename T>
const T& MinMax<T>::max() const {
    if (!has_value_) {
        throw logic_error("nema dodanih vrijednosti");
    }
    return max_val_;
}

int main() {
    MinMax<int> mm;

    try {
        cout << mm.min() << '\n';
    }
    catch (const logic_error& e) {
        cout << "greska: " << e.what() << '\n';
    }

    for (int x : {15, 3, 42, 8, 27, 1}) {
        mm.add(x);
    }

    cout << "min: " << mm.min() << ", max: " << mm.max() << '\n';

    MinMax<string> words;
    for (const string& w : { "jabuka", "banana", "tresnja", "ananas" }) {
        words.add(w);
    }
    cout << "prva: " << words.min() << ", zadnja: " << words.max() << '\n';
}