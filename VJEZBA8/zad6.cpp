// Vjezba 8, zadatak 6: u programu je 6 gresaka. Tri javlja kompajler, a tri se vide tek u ispisu.
// Ispravite ih tako da program ispise ocekivani ispis s dna datoteke.

#include <iostream>
#include <string>
#include <vector>

using namespace std;

/*
Zasto kompajler ne moze otkriti zadnje tri greske?
Zato sto su nevirtualne metode, nevirtualni destruktor i primanje po vrijednosti
(object slicing) valjan C++ kod, pa se greska u logici/polimorfizmu vidi tek
u ispisu programa.

Kako bi override pomogao da se barem jedna od njih otkrije ranije?
Klju?na rijec override provjerava da funkcija u izvedenoj klasi nadjacava
virtualnu funkciju u baznoj klasi. Buduci da Notification::send() nije bila
virtualna, override bi odmah upozorio da se ne nadjacava virtualna metoda.
*/

class Notification {
protected:
    // GRESKA 3 (kompajler): recipient je bio private, pa Email i Sms nisu mogli do njega; promijenjeno u protected.
    string recipient;

public:
    Notification(const string& r) : recipient(r) {}

    // GRESKA 5 (ispis): destruktor nije bio virtualan pa se pri delete n nije pozivao ~Email(); dodan virtual.
    virtual ~Notification() { cout << "~Notification\n"; }

    // GRESKA 4 (ispis): send() nije bio virtualan pa se preko pokazivaca uvijek zvao Notification::send(); dodan virtual.
    virtual void send() const { cout << "obavijest za " << recipient << '\n'; }
};

class Email : public Notification {
    string subject;

public:
    // GRESKA 1 (kompajler): nedostajao je poziv baznog konstruktora Notification(r) u inicijalizacijskoj listi.
    Email(const string& r, const string& s) : Notification(r), subject(s) {}

    ~Email() { cout << "~Email\n"; }

    void send() const override { cout << "email za " << recipient << ": " << subject << '\n'; }
};

// GRESKA 2 (kompajler): nedostajao je 'public' ispred Notification pa je nasljedivanje bilo privatno.
class Sms : public Notification {
    string text;

public:
    Sms(const string& r, const string& t) : Notification(r), text(t) {}

    void send() const override { cout << "SMS za " << recipient << ": " << text << '\n'; }
};

// GRESKA 6 (ispis): parametar je bio po vrijednosti (Notification n), sto uzrokuje object slicing; promijenjeno u const Notification& n.
void send_twice(const Notification& n)
{
    n.send();
    n.send();
}

int main()
{
    vector<Notification*> inbox;
    inbox.push_back(new Email("Ana", "Kolokvij u petak"));
    inbox.push_back(new Sms("Marko", "Kasnim 10 min"));

    for (Notification* n : inbox)
        n->send();
    cout << "---\n";
    send_twice(*inbox[1]);
    cout << "---\n";

    for (Notification* n : inbox)
        delete n;
    return 0;
}

/*
Ocekivani ispis:

    email za Ana: Kolokvij u petak
    SMS za Marko: Kasnim 10 min
    ---
    SMS za Marko: Kasnim 10 min
    SMS za Marko: Kasnim 10 min
    ---
    ~Email
    ~Notification
    ~Notification
*/