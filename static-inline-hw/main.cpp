#include <iostream>
#include <string>
#include <windows.h>

class Player {
public:
    Player(std::string name, unsigned level)
        : name{std::move(name)}, level{level > maxLevel ? 1u : level} {
        ++createdCount;
        ++aliveCount;
    }

    ~Player() {
        --aliveCount;
    }

    Player(const Player& other)
        : name{other.name}, level{other.level} {
        ++aliveCount;
    }

    Player& operator=(const Player& other) {
        if (this == &other) return *this;
        name = other.name;
        level = other.level;
        return *this;
    }

    static unsigned getCreatedCount() { return createdCount; }
    static unsigned getAliveCount()   { return aliveCount; }
    static unsigned getMaxLevel()     { return maxLevel; }

    void print() const {
        std::cout << name << ", level " << level << std::endl;
    }

private:
    std::string name;
    unsigned level;
    static inline unsigned createdCount{};
    static inline unsigned aliveCount{};
    static inline const unsigned maxLevel{100};
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << "До создания игроков:" << std::endl;
    std::cout << "Created: " << Player::getCreatedCount() << std::endl;
    std::cout << "Alive: " << Player::getAliveCount() << std::endl;
    std::cout << "Max level: " << Player::getMaxLevel() << std::endl;

    {
        Player p1("Alice", 50);
        Player p2("Bob", 200);
        Player p3("Charlie", 30);

        std::cout << "\nПосле создания трёх игроков:" << std::endl;
        std::cout << "Created: " << Player::getCreatedCount() << std::endl;
        std::cout << "Alive: " << Player::getAliveCount() << std::endl;
        p1.print();
        p2.print();
        p3.print();

        Player p4 = p1;
        std::cout << "\nПосле копирования p1 в p4:" << std::endl;
        std::cout << "Created: " << Player::getCreatedCount() << std::endl;
        std::cout << "Alive: " << Player::getAliveCount() << std::endl;
        p4.print();

        Player p5("Dave", 10);
        p5 = p2;
        std::cout << "\nПосле присваивания p2 в p5:" << std::endl;
        std::cout << "Created: " << Player::getCreatedCount() << std::endl;
        std::cout << "Alive: " << Player::getAliveCount() << std::endl;
        p5.print();
    }

    std::cout << "\nПосле выхода из блока:" << std::endl;
    std::cout << "Created: " << Player::getCreatedCount() << std::endl;
    std::cout << "Alive: " << Player::getAliveCount() << std::endl;

    return 0;
}
