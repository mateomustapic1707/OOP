#include <fstream>
#include <iostream>
#include <string>

class Money {
private:
    int total_cents;

public:
    Money(int euros = 0, int cents = 0) : total_cents(euros * 100 + cents) {}

    Money& operator+=(const Money& other) {
        total_cents += other.total_cents;
        return *this;
    }

    friend Money operator+(const Money& lhs, const Money& rhs) {
        Money res = lhs;
        res += rhs;
        return res;
    }

    bool operator<(const Money& other) const {
        return total_cents < other.total_cents;
    }

    friend std::ostream& operator<<(std::ostream& os, const Money& m) {
        int euros = m.total_cents / 100;
        int cents = m.total_cents % 100;
        if (cents < 0) cents = -cents;

        os << euros << '.';
        if (cents < 10) {
            os << '0';
        }
        os << cents << " EUR";
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Money& m) {
        int euros = 0;
        int cents = 0;
        char dot = ' ';

        if (is >> euros >> dot >> cents) {
            if (dot != '.') {
                is.setstate(std::ios::failbit);
            }
            else {
                m.total_cents = euros * 100 + cents;
            }
        }
        return is;
    }
};

int main()
{
    Money a(1, 5);
    Money b(0, 95);
    std::cout << a << " + " << b << " = " << a + b << '\n';

    std::ifstream in("racun.txt");
    if (!in) {
        std::cout << "Datoteka racun.txt ne postoji\n";
        return 1;
    }

    std::string item;
    Money price;
    Money total;
    Money max_price;
    std::string max_item;
    int count = 0;
    while (in >> item >> price) {
        total += price;
        if (max_price < price) {
            max_price = price;
            max_item = item;
        }
        ++count;
    }
    if (!in.eof())
        std::cout << "Neispravan zapis: " << item << '\n';

    std::cout << "Stavki: " << count << '\n';
    std::cout << "Ukupno: " << total << '\n';
    std::cout << "Najskuplje: " << max_item << ' ' << max_price << '\n';
    return 0;
}