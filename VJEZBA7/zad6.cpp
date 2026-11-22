#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

struct WordCount {
    string word;
    int count;
};

string clean(const string& word) {
    string result;
    for (unsigned char c : word) {
        if (isalpha(c)) {
            result += static_cast<char>(tolower(c));
        }
    }
    return result;
}

int main() {
    ifstream file("tekst.txt");
    if (!file) {
        cerr << "Ne mogu otvoriti datoteku tekst.txt\n";
        return 1;
    }

    map<string, int> freq;
    string raw_word;

    while (file >> raw_word) {
        string cleaned = clean(raw_word);
        if (!cleaned.empty()) {
            ++freq[cleaned];
        }
    }

    cout << "razlicitih rijeci: " << freq.size() << '\n';
    cout << "alice: " << freq["alice"] << '\n';

    vector<WordCount> words;
    words.reserve(freq.size());
    for (const auto& entry : freq) {
        words.push_back({ entry.first, entry.second });
    }

    sort(words.begin(), words.end(), [](const WordCount& a, const WordCount& b) {
        if (a.count != b.count) {
            return a.count > b.count;
        }
        return a.word < b.word;
        });

    size_t limit = min<size_t>(5, words.size());
    for (size_t i = 0; i < limit; ++i) {
        cout << words[i].word << ": " << words[i].count << '\n';
    }

    return 0;
}