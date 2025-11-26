//1 
#include <iostream>
#include <cmath>
using namespace std;

class Triangle {
protected:
    double a, b, c;
public:
    Triangle() {
        a = b = c = 0;
    }

    Triangle(double aa, double bb, double cc) {
        setSides(aa, bb, cc);
    }

    void setSides(double aa, double bb, double cc) {
        if (aa > 0 && bb > 0 && cc > 0 &&
            aa + bb > cc && aa + cc > bb && bb + cc > aa) {
            a = aa;
            b = bb;
            c = cc;
        } else {
            a = b = c = 0;
        }
    }

    void setA(double aa) { setSides(aa, b, c); }
    void setB(double bb) { setSides(a, bb, c); }
    void setC(double cc) { setSides(a, b, cc); }

    double getA() const { return a; }
    double getB() const { return b; }
    double getC() const { return c; }

    double perimeter() const {
        return a + b + c;
    }

    void angles(double &A, double &B, double &C) const {
        if (a <= 0 || b <= 0 || c <= 0) {
            A = B = C = 0;
            return;
        }
        double cosA = (b*b + c*c - a*a) / (2*b*c);
        double cosB = (a*a + c*c - b*b) / (2*a*c);
        if (cosA < -1) cosA = -1;
        if (cosA > 1) cosA = 1;
        if (cosB < -1) cosB = -1;
        if (cosB > 1) cosB = 1;
        A = acos(cosA) * 180.0 / M_PI;
        B = acos(cosB) * 180.0 / M_PI;
        C = 180.0 - A - B;
    }

    void print() const {
        cout << "Трикутник зі сторонами: a = " << a
             << ", b = " << b << ", c = " << c << "\n";
        cout << "Периметр: " << perimeter() << "\n";
    }
};

class Equilateral : public Triangle {
    double area;
public:
    Equilateral() : Triangle() {
        area = 0;
    }

    Equilateral(double side) : Triangle(side, side, side) {
        area = 0;
    }

    void setSide(double side) {
        setSides(side, side, side);
    }

    void computeArea() {
        if (a > 0)
            area = sqrt(3.0) * a * a / 4.0;
        else
            area = 0;
    }

    double getArea() const {
        return area;
    }

    void print() const {
        cout << "Рівносторонній трикутник: сторона a = " << a << "\n";
        cout << "Периметр: " << perimeter() << "\n";
        cout << "Площа: " << area << "\n";
    }
};

int main() {
    double a, b, c;
    cout << "Введіть сторони трикутника a b c: ";
    cin >> a >> b >> c;

    Triangle t(a, b, c);
    t.print();
    double A, B, C;
    t.angles(A, B, C);
    cout << "Кути трикутника: A = " << A
         << ", B = " << B
         << ", C = " << C << "\n\n";

    double side;
    cout << "Введіть сторону рівностороннього трикутника: ";
    cin >> side;
    Equilateral eq(side);
    eq.computeArea();
    cout << "\nРівносторонній трикутник:\n";
    eq.print();

    return 0;
}

//2 
#include <iostream>
#include <cstring>
using namespace std;

class Processor {
    int mhz;
public:
    Processor() {
        mhz = 0;
    }

    Processor(int f) {
        mhz = f;
    }

    void setFreq(int f) {
        if (f > 0) mhz = f;
    }

    int getFreq() const {
        return mhz;
    }

    void print() const {
        cout << "Процесор: " << mhz << " МГц";
    }
};

class Computer {
protected:
    Processor cpu;
    char* brand;
    double price;
public:
    Computer() {
        brand = 0;
        price = 0;
    }

    Computer(const char* b, int f, double p) : cpu(f) {
        if (b) {
            brand = new char[strlen(b) + 1];
            strcpy(brand, b);
        } else {
            brand = 0;
        }
        price = p;
    }

    Computer(const Computer& other) : cpu(other.cpu) {
        if (other.brand) {
            brand = new char[strlen(other.brand) + 1];
            strcpy(brand, other.brand);
        } else {
            brand = 0;
        }
        price = other.price;
    }

    Computer& operator=(const Computer& other) {
        if (this != &other) {
            cpu = other.cpu;
            if (brand) delete[] brand;
            if (other.brand) {
                brand = new char[strlen(other.brand) + 1];
                strcpy(brand, other.brand);
            } else {
                brand = 0;
            }
            price = other.price;
        }
        return *this;
    }

    virtual ~Computer() {
        if (brand) delete[] brand;
    }

    virtual void print() const {
        cout << "Комп'ютер\n";
        cout << " Марка: " << (brand ? brand : "невідомо") << "\n";
        cout << " Ціна: " << price << " грн\n";
        cout << " ";
        cpu.print();
        cout << "\n";
    }
};

class PublicMonitorPC : public Computer {
    double monitor;
public:
    PublicMonitorPC() : Computer() {
        monitor = 0;
    }

    PublicMonitorPC(const char* b, int f, double p, double m)
        : Computer(b, f, p) {
        monitor = m;
    }

    ~PublicMonitorPC() {
    }

    void print() const {
        cout << "Публічний комп'ютер з монітором\n";
        Computer::print();
        cout << " Розмір монітора: " << monitor << " дюймів\n";
    }
};

class PrivateMonitorPC : private Computer {
    double monitor;
public:
    PrivateMonitorPC() : Computer() {
        monitor = 0;
    }

    PrivateMonitorPC(const char* b, int f, double p, double m)
        : Computer(b, f, p) {
        monitor = m;
    }

    ~PrivateMonitorPC() {
    }

    void print() const {
        cout << "Приватний комп'ютер з монітором\n";
        Computer::print();
        cout << " Розмір монітора: " << monitor << " дюймів\n";
    }
};

int main() {
    Computer base("SimplePC", 2400, 15000);
    cout << "Базовий комп'ютер:\n";
    base.print();
    cout << "\n";

    PublicMonitorPC pub("GameBox", 3600, 32000, 27.0);
    cout << "Public-наступник:\n";
    pub.print();
    cout << "\n";

    PrivateMonitorPC priv("OfficeBox", 2800, 22000, 24.0);
    cout << "Private-наступник:\n";
    priv.print();
    cout << "\n";

    char buf[50];
    int f;
    double p, m;
    cout << "Введіть свою конфігурацію (марка частота(МГц) ціна розмір_монітора):\n";
    cin >> buf >> f >> p >> m;
    PublicMonitorPC userPC(buf, f, p, m);
    cout << "\nВаш комп'ютер:\n";
    userPC.print();

    return 0;
}


//3 
#include <iostream>
#include <cstring>
using namespace std;

class Person {
protected:
    char* name;
    int age;

    void copyFrom(const Person& other) {
        if (name) delete[] name;
        if (other.name) {
            name = new char[strlen(other.name) + 1];
            strcpy(name, other.name);
        } else {
            name = 0;
        }
        age = other.age;
    }

    virtual void readFields(istream& is) {
        char buf[100];
        cout << "Введіть ПІБ: ";
        is >> ws;
        is.getline(buf, 100);
        if (name) delete[] name;
        name = new char[strlen(buf) + 1];
        strcpy(name, buf);
        cout << "Введіть вік: ";
        is >> age;
    }

    virtual void printFields(ostream& os) const {
        os << "ПІБ: " << (name ? name : "невідомо")
           << ", вік: " << age;
    }

public:
    Person() {
        name = 0;
        age = 0;
    }

    Person(const char* n, int a) {
        if (n) {
            name = new char[strlen(n) + 1];
            strcpy(name, n);
        } else {
            name = 0;
        }
        age = a;
    }

    Person(const Person& other) {
        name = 0;
        copyFrom(other);
    }

    Person& operator=(const Person& other) {
        if (this != &other)
            copyFrom(other);
        return *this;
    }

    virtual ~Person() {
        if (name) delete[] name;
    }

    friend istream& operator>>(istream& is, Person& p) {
        p.readFields(is);
        return is;
    }

    friend ostream& operator<<(ostream& os, const Person& p) {
        p.printFields(os);
        return os;
    }
};

class Employee : public Person {
    char* position;
    double salary;

    void copyFromEmployee(const Employee& other) {
        Person::copyFrom(other);
        if (position) delete[] position;
        if (other.position) {
            position = new char[strlen(other.position) + 1];
            strcpy(position, other.position);
        } else {
            position = 0;
        }
        salary = other.salary;
    }

    virtual void readFields(istream& is) {
        Person::readFields(is);
        char buf[100];
        cout << "Введіть посаду: ";
        is >> ws;
        is.getline(buf, 100);
        if (position) delete[] position;
        position = new char[strlen(buf) + 1];
        strcpy(position, buf);
        cout << "Введіть оклад: ";
        is >> salary;
    }

    virtual void printFields(ostream& os) const {
        Person::printFields(os);
        os << ", посада: " << (position ? position : "невідомо")
           << ", оклад: " << salary;
    }

public:
    Employee() : Person() {
        position = 0;
        salary = 0;
    }

    Employee(const char* n, int a, const char* pos, double s)
        : Person(n, a) {
        if (pos) {
            position = new char[strlen(pos) + 1];
            strcpy(position, pos);
        } else {
            position = 0;
        }
        salary = s;
    }

    Employee(const Employee& other) : Person(other) {
        position = 0;
        copyFromEmployee(other);
    }

    Employee& operator=(const Employee& other) {
        if (this != &other) {
            copyFromEmployee(other);
        }
        return *this;
    }

    virtual ~Employee() {
        if (position) delete[] position;
    }

    friend istream& operator>>(istream& is, Employee& e) {
        e.readFields(is);
        return is;
    }

    friend ostream& operator<<(ostream& os, const Employee& e) {
        e.printFields(os);
        return os;
    }
};

int main() {
    Employee e1("Іваненко Іван", 30, "менеджер", 15000);
    cout << "Початковий службовець:\n";
    cout << e1 << "\n\n";

    Employee e2 = e1;
    cout << "Копія службовця (конструктор копіювання):\n";
    cout << e2 << "\n\n";

    Employee e3;
    cout << "Введення службовця з клавіатури:\n";
    cin >> e3;
    cout << "\nВи ввели:\n";
    cout << e3 << "\n\n";

    cout << "Присвоювання e2 = e3:\n";
    e2 = e3;
    cout << "e2 після присвоювання:\n";
    cout << e2 << "\n";

    return 0;
}
