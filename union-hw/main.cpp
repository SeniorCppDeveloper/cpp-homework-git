#include <iostream>
#include <string>
#include <cstddef>
#include <windows.h>

class Value {
public:
    enum class Type { Int, Double, Char };

    Value(int v)    : type{Type::Int}    { i = v; addHistory(Type::Int); }
    Value(double v) : type{Type::Double} { d = v; addHistory(Type::Double); }
    Value(char v)   : type{Type::Char}   { c = v; addHistory(Type::Char); }

    Type getType() const { return type; }

    void print() const {
        switch (type) {
            case Type::Int:    std::cout << "int: "    << i << std::endl; break;
            case Type::Double: std::cout << "double: " << d << std::endl; break;
            case Type::Char:   std::cout << "char: "   << c << std::endl; break;
        }
    }

    void toDouble() {
        if (type == Type::Double) return;
        if (type == Type::Int)  d = static_cast<double>(i);
        else                    d = static_cast<double>(c);
        type = Type::Double;
        addHistory(Type::Double);
        ++totalChanges;
    }

    void toInt() {
        if (type == Type::Int) return;
        if (type == Type::Double) i = static_cast<int>(d);
        else                      i = static_cast<int>(c);
        type = Type::Int;
        addHistory(Type::Int);
        ++totalChanges;
    }

    void toChar() {
        if (type == Type::Char) return;
        if (type == Type::Double) c = static_cast<char>(static_cast<int>(d));
        else                      c = static_cast<char>(i);
        type = Type::Char;
        addHistory(Type::Char);
        ++totalChanges;
    }

    static std::size_t getChangeCount() { return totalChanges; }

    void printHistory() const {
        for (std::size_t k = 0; k < historySize; ++k) {
            if (k) std::cout << ", ";
            switch (history[k]) {
                case Type::Int:    std::cout << "Int";    break;
                case Type::Double: std::cout << "Double"; break;
                case Type::Char:   std::cout << "Char";   break;
            }
        }
        std::cout << std::endl;
    }

private:
    Type type;
    union { int i; double d; char c; };
    Type history[10];
    std::size_t historySize{};
    static inline std::size_t totalChanges{};

    void addHistory(Type t) {
        if (historySize < 10) history[historySize++] = t;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << "=== Создание ===" << std::endl;
    Value v1(42);
    Value v2(3.14);
    Value v3('A');
    v1.print();
    v2.print();
    v3.print();

    std::cout << "\n=== Преобразования ===" << std::endl;
    v1.toDouble();
    v1.print();
    v2.toInt();
    v2.print();
    v3.toInt();
    v3.print();

    std::cout << "\n=== История v1 ===" << std::endl;
    v1.printHistory();

    std::cout << "\n=== Общий счётчик изменений ===" << std::endl;
    std::cout << "Total changes: " << Value::getChangeCount() << std::endl;

    std::cout << "\n=== Размер Value ===" << std::endl;
    std::cout << "sizeof(Value) = " << sizeof(Value) << " байт" << std::endl;

    return 0;
}
