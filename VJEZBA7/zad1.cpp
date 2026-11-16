#include <iostream>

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
inline std::ostream& operator<<(std::ostream& os, const Vec2& v) {
    os << '(' << v.x << ", " << v.y << ')';
    return os;
}

int main()
{
    Vec2 player{ 2, 3 };
    Vec2 right{ 1, 0 };
    Vec2 down{ 0, 1 };

    player += right;
    std::cout << player << '\n';
    player += 2 * down;
    std::cout << player << '\n';
    Vec2 target = player + right * 3 - down;
    std::cout << target << '\n';

    Vec2 enemy{ 6, 4 };
    std::cout << (target == enemy) << ' ' << (player != enemy) << '\n';
    std::cout << player << " -> " << target << '\n';
    return 0;
}