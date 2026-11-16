// Vjezba 7, zadatak 2: napisite klasu Money i operatore iznad main.
// Datoteka racun.txt mora biti u mapi iz koje se program pokrece.

#include <fstream>
#include <iostream>
#include <string>

class Money {
	int total_cents;
public:
	Money(int euros = 0, int cents = 0) {
		total_cents = euros * 100 + (euros < 0 ? -cents : cents);
	}
	int get_total_cents() const {
		return total_cents;
	}
	Money& operator+=(const Money& other) {
		total_cents += other.total_cents;
		return *this;
	}
	friend Money operator+(Money lhs, const Money& rhs) {
		lhs += rhs;
		return lhs;
	}
	bool operator<(const Money& other) const {
		return total_cents < other.total_cents;
	}
	bool operator>(const Money& other) const { return other < *this; }
	bool operator<=(const Money& other) const { return other < *this; }
	bool operator>=(const Money& other) const { return other < *this; }
	bool operator==(const Money& other) const { return other < *this; }
	bool operator!=(const Money&other) const { return other < *this; }

	friend std::ostream& operator<<(std::ostream& out, const Money& m) {
		int euros = m.total_cents/100;
		int cents = std::abs(m.total_cents % 100);
		if(m.total_cents < 0)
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

/*
Ocekivani ispis:

    1.05 EUR + 0.95 EUR = 2.00 EUR
    Neispravan zapis: Sok
    Stavki: 5
    Ukupno: 17.23 EUR
    Najskuplje: Kava 7.99 EUR
*/
