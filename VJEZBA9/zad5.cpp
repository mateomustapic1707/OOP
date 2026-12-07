// Program za testiranje: zadatak 5
// Strukturu Position, enum Tile, klasu Map i funkciju print napisite iznad funkcije main.
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Position {
    int x = 0;
    int y = 0;

    Position operator+(const Position& other) const {
        return Position{ x + other.x, y + other.y };
    }

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
};

enum class Tile {
    Wall,
    Floor,
    Door
};

class Map {
private:
    int width_ = 0;
    int height_ = 0;
    std::vector<Tile> tiles_;

    std::size_t index(Position p) const {
        if (!contains(p)) {
            throw std::out_of_range("pozicija izvan mape");
        }
        return static_cast<std::size_t>(p.y) * static_cast<std::size_t>(width_) +
            static_cast<std::size_t>(p.x);
    }

public:
    Map(const std::vector<std::string>& rows) {
        if (rows.empty() || rows[0].empty()) {
            throw std::invalid_argument("mapa ne moze biti prazna");
        }

        height_ = static_cast<int>(rows.size());
        width_ = static_cast<int>(rows[0].size());
        tiles_.reserve(static_cast<std::size_t>(width_) * static_cast<std::size_t>(height_));

        for (const auto& row : rows) {
            if (static_cast<int>(row.size()) != width_) {
                throw std::invalid_argument("retci mape nisu jednako dugi");
            }
            for (char ch : row) {
                switch (ch) {
                case '#': tiles_.push_back(Tile::Wall); break;
                case '.': tiles_.push_back(Tile::Floor); break;
                case 'D': tiles_.push_back(Tile::Door); break;
                default:
                    throw std::invalid_argument(std::string("nepoznat znak u mapi: ") + ch);
                }
            }
        }
    }

    int width() const { return width_; }
    int height() const { return height_; }

    bool contains(Position p) const {
        return p.x >= 0 && p.x < width_ && p.y >= 0 && p.y < height_;
    }

    Tile at(Position p) const {
        return tiles_[index(p)];
    }

    void set(Position p, Tile t) {
        tiles_[index(p)] = t;
    }

    bool is_walkable(Position p) const {
        if (!contains(p)) {
            return false;
        }
        return at(p) != Tile::Wall;
    }
};

void print(const Map& map, Position player) {
    for (int y = 0; y < map.height(); ++y) {
        for (int x = 0; x < map.width(); ++x) {
            Position p{ x, y };
            if (p == player) {
                std::cout << '@';
            }
            else {
                switch (map.at(p)) {
                case Tile::Wall:  std::cout << '#'; break;
                case Tile::Floor: std::cout << '.'; break;
                case Tile::Door:  std::cout << 'D'; break;
                }
            }
        }
        std::cout << '\n';
    }
}

int main() {
    Map map({
        "#######",
        "#.....#",
        "#.###.D",
        "#.....#",
        "#######"
        });

    const Position up{ 0, -1 }, down{ 0, 1 }, left{ -1, 0 }, right{ 1, 0 };
    Position player{ 1, 1 };
    print(map, player);

    // igrac pokusa napraviti ove korake; u zid ne moze
    std::vector<Position> moves = { up, left, down, down, right, right, right, right, up, right };
    for (Position m : moves) {
        Position next = player + m;
        if (map.is_walkable(next))
            player = next;
    }
    std::cout << "igrac je na (" << player.x << ", " << player.y << ")\n";

    map.set({ 3, 2 }, Tile::Floor);        // srusen zid u sredini
    print(map, player);

    try {
        map.set({ 7, 2 }, Tile::Floor);
    }
    catch (const std::out_of_range& e) {
        std::cout << "greska: " << e.what() << '\n';
    }

    try {
        Map bad({ "####", "#..", "####" });
    }
    catch (const std::invalid_argument& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
}