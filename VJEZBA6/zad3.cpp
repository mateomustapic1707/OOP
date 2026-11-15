// Vjezba 6, zadatak 3: kompletni program

#define _CRT_SECURE_NO_WARNINGS    // za Visual Studio: dopusta std::fopen
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

// Klasa LogFile koja upravlja otvaranjem i zatvaranjem datoteke (RAII princip)
class LogFile {
    std::FILE* f;

public:
    // Konstruktor otvara datoteku za dodavanje na kraj ("a")
    LogFile(const std::string& name) {
        f = std::fopen(name.c_str(), "a");
    }

    // Destruktor automatski zatvara datoteku
    ~LogFile() {
        if (f) {
            std::fclose(f);
        }
    }

    // Zabranjujemo kopiranje kako bismo sprije?ili dvostruko zatvaranje iste datoteke
    LogFile(const LogFile&) = delete;
    LogFile& operator=(const LogFile&) = delete;

    // Metoda za zapisivanje retka (automatski dodaje novi red "\n")
    void write(const std::string& line) {
        if (f) {
            std::string temp = line + "\n";
            std::fputs(temp.c_str(), f);
        }
    }
};

// Funkcija log_songs zapisuje pjesme u "played.log"
int log_songs(const std::vector<std::string>& titles) {
    LogFile log("played.log");
    int count = 0;

    for (const auto& title : titles) {
        if (title == "STOP") {
            break; // Preida rad ?im nai?e na "STOP"
        }
        log.write(title);
        count++;
    }

    return count; // Vra?a broj zapisanih naslova
}

int main()
{
    std::remove("played.log");    // brise datoteku iz prethodnog pokretanja
    int n = log_songs({ "Superhero", "Sports", "STOP", "Matador" });
    std::cout << n << '\n';
    std::cout << log_songs({ "One Rizla" }) << '\n';

    // ispis sadrzaja datoteke
    std::FILE* f = std::fopen("played.log", "r");
    if (f) {
        char line[100];
        while (std::fgets(line, sizeof line, f))
            std::cout << line;
        std::fclose(f);
    }
    return 0;
}