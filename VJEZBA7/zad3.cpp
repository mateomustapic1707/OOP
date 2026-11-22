#include <iostream>
#include <utility>

using namespace std;

class IntStack {
	int* data;
	int sz;
	int cap;
public:
	IntStack(int initial_cap = 2) : sz(0), cap(initial_cap) {
		data = new int[cap];
	}

	// Copy konstruktor
	IntStack(const IntStack& other) : sz(other.sz), cap(other.cap) {
		cout << "copy konstruktor\n";
		data = new int[cap];
		for (int i = 0; i < sz; ++i) {
			data[i] = other.data[i];
		}
	}

	// Copy assignment
	IntStack& operator=(const IntStack& other) {
		cout << "copy assignment\n";
		if (this == &other) {
			return *this;
		}
		int* new_data = new int[other.cap];
		for (int i = 0; i < other.sz; ++i) {
			new_data[i] = other.data[i];
		}
		delete[] data;
		data = new_data;
		sz = other.sz;
		cap = other.cap;
		return *this;
	}

	// Move konstruktor
	IntStack(IntStack&& other) noexcept
		: data(other.data), sz(other.sz), cap(other.cap) {
		cout << "move konstruktor\n";
		other.data = nullptr;
		other.sz = 0;
		other.cap = 0;
	}

	// Move assignment
	IntStack& operator=(IntStack&& other) noexcept {
		cout << "move assignment\n";
		if (this == &other) {
			return *this;
		}
		delete[] data;
		data = other.data;
		sz = other.sz;
		cap = other.cap;
		other.data = nullptr;
		other.sz = 0;
		other.cap = 0;
		return *this;
	}

	~IntStack() {
		delete[] data;
	}

	void push(int x) {
		if (sz == cap) {
			cap = (cap == 0) ? 2 : cap * 2;
			int* new_data = new int[cap];
			for (int i = 0; i < sz; ++i) {
				new_data[i] = data[i];
			}
			delete[] data;
			data = new_data;
		}
		data[sz++] = x;
	}

	void pop() {
		if (sz > 0) {
			sz--;
		}
	}

	int top() const {
		return data[sz - 1];
	}

	bool empty() const {
		return sz == 0;
	}

	int size() const {
		return sz;
	}

	int capacity() const {
		return cap;
	}
};

int main() {
	IntStack s;
	for (int i = 1; i <= 5; ++i)
		s.push(i * 10);
	cout << s.size() << ' ' << s.capacity() << ' ' << s.top() << '\n';

	IntStack c = s;
	c.pop();
	c.push(99);
	cout << s.top() << ' ' << c.top() << '\n';

	IntStack m = std::move(c);
	cout << "c size/cap: " << c.size() << ' ' << c.capacity() << '\n';

	IntStack a;
	a = s;
	a = a;

	IntStack ma;
	ma = std::move(m);
	cout << "m size/cap: " << m.size() << ' ' << m.capacity() << '\n';

	while (!s.empty()) {
		cout << s.top() << ' ';
		s.pop();
	}
	cout << '\n';
	return 0;
}