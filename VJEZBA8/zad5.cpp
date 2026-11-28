// Vjezba 8, zadatak 5: napisite klase Account, SavingsAccount i CurrentAccount iznad funkcija.

#include <iostream>
#include <string>
#include <vector>

using namespace std;

/*
Odgovor na pitanje:
Zasto end_by_value ne doda kamatu, a end_by_ref doda?
- end_by_value(Account a) prima objekt po vrijednosti, pri cemu dolazi do rezanja
  objekta (object slicing): stvara se kopija tipa Account (bez dijela SavingsAccount
  i bez njegove kamatne stope), a month_end() se poziva na toj privremenoj kopiji koja
  se odmah unisti na kraju funkcije, pa originalni objekt ana ostaje nepromijenjen.
- end_by_ref(Account& a) prima referencu na stvarni objekt ana, pa se month_end()
  izvrsava polimorfno nad pravim objektom SavingsAccount i mijenja njegovo stanje.
*/

class Account {
    string owner;
    double balance;

protected:
    void change(double amount) {
        balance += amount;
    }

public:
    Account(const string& owner, double initial_balance)
        : owner(owner), balance(initial_balance) {
    }

    virtual ~Account() = default;

    double get_balance() const {
        return balance;
    }

    virtual bool withdraw(double amount) {
        if (amount < 0 || balance - amount < 0) {
            return false;
        }
        change(-amount);
        return true;
    }

    virtual void month_end() {}

    virtual void print() const {
        cout << owner << ": " << balance << '\n';
    }
};

class SavingsAccount : public Account {
    double rate;

public:
    SavingsAccount(const string& owner, double initial_balance, double rate)
        : Account(owner, initial_balance), rate(rate) {
    }

    void month_end() override {
        change(get_balance() * rate);
    }
};

class CurrentAccount : public Account {
    double overdraft_limit;

public:
    CurrentAccount(const string& owner, double initial_balance, double overdraft_limit)
        : Account(owner, initial_balance), overdraft_limit(overdraft_limit) {
    }

    bool withdraw(double amount) override {
        if (amount < 0 || get_balance() - amount < -overdraft_limit) {
            return false;
        }
        change(-amount);
        return true;
    }
};

void end_by_value(Account a) { a.month_end(); }
void end_by_ref(Account& a) { a.month_end(); }

int main()
{
    // SavingsAccount: vlasnik, pocetno stanje, kamatna stopa
    SavingsAccount ana("Ana", 1000, 0.01);
    // CurrentAccount: vlasnik, pocetno stanje, dopusteni minus
    CurrentAccount marko("Marko", 100, 500);

    std::vector<Account*> accounts = { &ana, &marko };

    for (Account* a : accounts)
        std::cout << a->withdraw(300) << ' ';
    std::cout << '\n';
    for (Account* a : accounts)
        a->print();

    end_by_value(ana);
    ana.print();
    end_by_ref(ana);
    ana.print();
    return 0;
}

/*
Ocekivani ispis:

    1 1
    Ana: 700
    Marko: -200
    Ana: 700
    Ana: 707
*/