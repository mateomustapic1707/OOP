#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

template <typename T>
class MinMax {
private:
	T min_val{};
	T max_val{};
	bool has_value{};
public:
	void add(const &T x);
	const T& min const;
	const T& max const;
};

template <typename T>
void MinMax<T>::add(const &T x) {
	if (!has_value) {
		min_val = x;
		max_val = x;
		has_value = true;
		return;
	}
	if (x < min_val) {
		min_val = x;
	}
	if (x > max_val) {
		max_val = x;
	}
}

template <typename T>
const T& MinMax<T>::min() const {
	if (!has_value) {
		throw logic_error("Nema vrijednost");
	}
	return min_val;
}

template <typename T>
const T& MinMax::max() const {
	if (!has_value) {
		throw logic_error("Nema vrijdnost");
	}
	return max_val;
}



struct Song {
	std::string title;
	std::string artist;
	int seconds;
};



/* Ovdje napisite operatore < i <<.
   operator< usporedjuje pjesme po trajanju, a operator<< ispisuje naslov i trajanje. */

int main() {
	// objekt predstavlja raspon temperatura
	MinMax<int> temp_range;
	for (int t : {4, -2, 7, 0, 3})
		temp_range.add(t);
	std::cout << temp_range.min() << ' ' << temp_range.max() << '\n';

	// objekt predstavlja raspon cijena
	MinMax<double> price_range;
	price_range.add(2.5);
	std::cout << price_range.min() << ' ' << price_range.max() << '\n';
	price_range.add(1.99);
	price_range.add(3.2);
	std::cout << price_range.min() << ' ' << price_range.max() << '\n';

	// objekt predstavlja najkracu i najduzu pjesmu
	MinMax<Song> song_range;
	song_range.add({ "Darkness", "RATM", 221 });          // naslov, izvodjac, sekunde
	song_range.add({ "B.Y.O.B.", "SOAD", 255 });
	song_range.add({ "Kalopsia", "QOTSA", 278 });
	song_range.add({ "Fight Like a Brave", "RHCP", 233 });
	std::cout << "najkraca: " << song_range.min() << '\n';
	std::cout << "najduza: " << song_range.max() << '\n';

	// objekt u koji nije dodana nijedna vrijednost
	MinMax<char> empty;
	try {
		std::cout << empty.min() << '\n';
	}
	catch (const std::logic_error& e) {
		std::cout << "greska: " << e.what() << '\n';
	}
}

/* Ocekivani ispis:
-2 7
2.5 2.5
1.99 3.2
najkraca: Darkness (3:41)
najduza: Kalopsia (4:38)
greska: nema vrijednosti
*/
