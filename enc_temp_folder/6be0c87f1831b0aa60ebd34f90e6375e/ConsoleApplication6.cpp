#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <stdexcept>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

const double PI = 3.14159265358979323846;
const double MIN_SIZE = 0.001, MAX_SIZE = 100000.0;

// ===== Безпечне введення: повторюємо запит, доки не введуть коректне число =====
void checkEof(istream& in) {                  // кінець потоку (Ctrl+Z / Ctrl+D) - виходимо
    if (in.eof()) { cout << "\nКінець введення.\n"; exit(0); }
}
int readInt(istream& in, const string& prompt, int lo, int hi) {
    int x;
    while (true) {
        cout << prompt;
        if (in >> x && in.peek() == '\n' && x >= lo && x <= hi) { in.ignore(1000, '\n'); return x; }
        checkEof(in);
        cout << "  Помилка: потрібне ціле число від " << lo << " до " << hi << ".\n";
        in.clear();                           // скидаємо стан помилки потоку
        in.ignore(10000, '\n');               // викидаємо сміття з рядка
    }
}
double readSize(istream& in, const string& prompt) {   // розмір від 0.001 до 100000
    double x;
    while (true) {
        cout << prompt;
        if (in >> x && in.peek() == '\n' && x >= MIN_SIZE && x <= MAX_SIZE) { in.ignore(1000, '\n'); return x; }
        checkEof(in);
        cout << "  Помилка: потрібне число від 0.001 до 100000 (через крапку).\n";
        in.clear();
        in.ignore(10000, '\n');
    }
}
// Друга лінія захисту: конструктори теж не приймають некоректні розміри
double check(double v, const string& name) {
    if (!(v >= MIN_SIZE && v <= MAX_SIZE))    // така форма ловить і NaN
        throw invalid_argument(name + " має бути від 0.001 до 100000.");
    return v;
}

// ===== Абстрактний базовий клас =====
class Body {
public:
    virtual ~Body() { cout << "  [~Body]\n"; }          // віртуальний деструктор
    virtual double volume() const = 0;                  // чиста віртуальна функція: об'єм
    virtual void print(ostream& out) const = 0;         // вивід інформації про тіло
    virtual string name() const = 0;                    // віртуальна: пізнє зв'язування
    string kind() const { return "Просторове тіло"; }   // НЕвіртуальна: раннє зв'язування
};

// ===== Паралелепіпед: V = a*b*c =====
class Box : public Body {
    double a, b, c;
public:
    Box(double a_, double b_, double c_) : a(check(a_, "Ребро a")), b(check(b_, "Ребро b")), c(check(c_, "Ребро c")) {}
    ~Box() { cout << "  [~Box]\n"; }
    double volume() const override { return a * b * c; }
    string name() const override { return "Паралелепіпед"; }
    void print(ostream& out) const override {
        out << name() << ": a=" << a << ", b=" << b << ", c=" << c << ", об'єм=" << volume() << "\n";
    }
};

// ===== Піраміда з прямокутною основою: V = a*b*h/3 =====
class Pyramid : public Body {
    double a, b, h;
public:
    Pyramid(double a_, double b_, double h_) : a(check(a_, "Сторона a")), b(check(b_, "Сторона b")), h(check(h_, "Висота h")) {}
    ~Pyramid() { cout << "  [~Pyramid]\n"; }
    double volume() const override { return a * b * h / 3.0; }
    string name() const override { return "Піраміда"; }
    void print(ostream& out) const override {
        out << name() << ": a=" << a << ", b=" << b << ", h=" << h << ", об'єм=" << volume() << "\n";
    }
};

// ===== Куля: V = 4/3 * pi * r^3 =====
class Ball : public Body {
    double r;
public:
    Ball(double r_) : r(check(r_, "Радіус r")) {}
    ~Ball() { cout << "  [~Ball]\n"; }
    double volume() const override { return 4.0 / 3.0 * PI * r * r * r; }
    string name() const override { return "Куля"; }
    void print(ostream& out) const override { out << name() << ": r=" << r << ", об'єм=" << volume() << "\n"; }
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);                          // українські літери в консолі Windows
    SetConsoleCP(65001);
#endif
    cout << fixed << setprecision(3);
    vector<Body*> bodies;                               // вказівники на БАЗОВИЙ клас
    while (true) {
        cout << "\n1-Паралелепіпед  2-Піраміда  3-Куля  4-Показати всі  5-Раннє/пізнє зв'язування  0-Вихід\n";
        int choice = readInt(cin, "Ваш вибір: ", 0, 5);
        if (choice == 0) break;
        try {
            if (choice == 1) {
                double a = readSize(cin, "  Ребро a: "), b = readSize(cin, "  Ребро b: "), c = readSize(cin, "  Ребро c: ");
                bodies.push_back(new Box(a, b, c));     // вказівник Body* вказує на Box
            }
            else if (choice == 2) {
                double a = readSize(cin, "  Сторона a: "), b = readSize(cin, "  Сторона b: "), h = readSize(cin, "  Висота h: ");
                bodies.push_back(new Pyramid(a, b, h));
            }
            else if (choice == 3) {
                bodies.push_back(new Ball(readSize(cin, "  Радіус r: ")));
            }
            else if (choice == 4) {
                if (bodies.empty()) cout << "  (список порожній)\n";
                for (size_t i = 0; i < bodies.size(); i++) {
                    cout << "  " << i + 1 << ". ";
                    bodies[i]->print(cout);             // пізнє зв'язування: викликається print потрібного класу
                }
            }
            else {
                if (bodies.empty()) cout << "  (спочатку додайте тіла)\n";
                for (const Body* p : bodies)            // p має тип Body*, але вказує на похідний об'єкт
                    cout << "  kind() (не віртуальна) -> " << p->kind() << " | name() (віртуальна) -> " << p->name() << "\n";
            }
        }
        catch (const invalid_argument& e) { cout << "Некоректне значення: " << e.what() << "\n"; }
        catch (const exception& e) { cout << "Інша помилка: " << e.what() << "\n"; }
    }
    for (Body* p : bodies) delete p;                    // віртуальний деструктор знищує об'єкти правильно
    cout << "Кінець програми.\n";
}