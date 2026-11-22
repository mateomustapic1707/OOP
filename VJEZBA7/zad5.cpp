// Vjezba 7, zadatak 5: kopirajte Vec2 iz zadatka 1 i napisite klasu InRange.

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Vec2 {
    int x;
    int y;

    // += kao ?lanska funkcija, vra?a referencu na *this
    Vec2& operator+=(const Vec2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    // -= kao ?lanska funkcija, vra?a referencu na *this
    Vec2& operator-=(const Vec2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }
};

// + kao globalna funkcija, napisana preko +=
inline Vec2 operator+(Vec2 lhs, const Vec2& rhs) {
    lhs += rhs;
    return lhs;
}

// - kao globalna funkcija, napisana preko -=
inline Vec2 operator-(Vec2 lhs, const Vec2& rhs) {
    lhs -= rhs;
    return lhs;
}

// Množenje s desne strane: v * 3
inline Vec2 operator*(Vec2 v, int scalar) {
    v.x *= scalar;
    v.y *= scalar;
    return v;
}

// Množenje s lijeve strane: 3 * v
inline Vec2 operator*(int scalar, Vec2 v) {
    v.x *= scalar;
    v.y *= scalar;
    return v;
}

// Operator ==
inline bool operator==(const Vec2& lhs, const Vec2& rhs) {
    return lhs.x == rhs.x && lhs.y == rhs.y;
}

// Operator !=
inline bool operator!=(const Vec2& lhs, const Vec2& rhs) {
    return !(lhs == rhs);
}

// Operator << za ispis u formatu (x, y)
inline ostream& operator<<(ostream& os, const Vec2& v) {
    os << '(' << v.x << ", " << v.y << ')';
    return os;
}

struct Enemy {
    string name;
    Vec2 pos;
};

class InRange {
    Vec2 center;
    int range;

public:
    InRange(Vec2 c, int r) : center(c), range(r) {}

    bool operator()(const Enemy& e) const {
        int dx = e.pos.x - center.x;
        int dy = e.pos.y - center.y;
        return dx * dx + dy * dy <= range * range;
    }
};

int main()
{
    vector<Enemy> enemies = {
        {"Goblin", {2, 2}}, {"Troll", {6, 1}}, {"Bat", {3, 5}},
        {"Ghost", {0, 0}}, {"Slime", {7, 7}}
    };
    Vec2 player{ 3, 3 };

    InRange near(player, 2);                                           // konstruktor, 2 je domet
    cout << near(enemies[0]) << ' ' << near(enemies[1]) << '\n';  // operator()

    int count_functor = count_if(enemies.begin(), enemies.end(), near);
    cout << count_functor << '\n';

    int range = 2;

    int count_lambda = count_if(enemies.begin(), enemies.end(), [player, range](const Enemy& e) {
        int dx = e.pos.x - player.x;
        int dy = e.pos.y - player.y;
        return dx * dx + dy * dy <= range * range;
        });
    cout << count_lambda << '\n';

    return 0;
}

/*
Ocekivani ispis:

    1 0
    2
    2
*/