// Vjezba 8, zadatak 1: prije pokretanja napisite sto ce program ispisati.

/*
Predvidjeni ispis prije dodavanja virtual ispred ~Base():
B M D
Derived::hello
Derived::greet
Base::hello
Derived::greet
~D ~M ~B
B M D
Derived::greet
~B

Objasnjenje poziva hello i greet:
- d.hello() -> Derived::hello: d je tipa Derived, a hello nije virtual pa se veze staticki na Derived.
- d.greet() -> Derived::greet: objekt je tipa Derived, pa se poziva verzija iz Derived.
- r.hello() -> Base::hello: r je referenca tipa Base&, a hello nije virtual pa se poziva prema statickom tipu reference (Base).
- r.greet() -> Derived::greet: greet je virtualna metoda pregazena u Derived, pa se poziva dinami?ki prema stvarnom objektu d (Derived).
- p->greet() -> Derived::greet: p je pokazivac tipa Base* na Derived objekt, a greet je virtualna metoda pa se poziva Derived::greet.

Zadnji redak ispisa nakon dodavanja virtual ispred ~Base():
~D ~M ~B
*/

#include <iostream>

struct Member {
    Member() { std::cout << "M "; }
    ~Member() { std::cout << "~M "; }
};

struct Base {
    Base() { std::cout << "B "; }
    virtual ~Base() { std::cout << "~B "; }
    void hello() const { std::cout << "Base::hello\n"; }
    virtual void greet() const { std::cout << "Base::greet\n"; }
};

struct Derived : public Base {
    Member m;
    Derived() { std::cout << "D\n"; }
    ~Derived() { std::cout << "~D "; }
    void hello() const { std::cout << "Derived::hello\n"; }
    void greet() const override { std::cout << "Derived::greet\n"; }
};

int main()
{
    {
        Derived d;
        d.hello();
        d.greet();
        Base& r = d;
        r.hello();
        r.greet();
    }
    std::cout << '\n';

    Base* p = new Derived;
    p->greet();
    delete p;
    std::cout << '\n';
    return 0;
}