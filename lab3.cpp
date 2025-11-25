//1.5
#include <iostream>
#include <cmath>
#include <cstring>
#include <ctime>
using namespace std;

class Triangle {
    double a, b, c;
    char color[20];
public:
    Triangle() {
        a = b = c = 1.0;
        strcpy(color, "білий");
    }

    Triangle(double aa, double bb, double cc, const char* col = "білий") {
        a = b = c = 1.0;
        strcpy(color, "білий");
        setSides(aa, bb, cc);
        setColor(col);
    }

    void setSides(double aa, double bb, double cc) {
        if (aa > 0 && bb > 0 && cc > 0 &&
            aa + bb > cc && aa + cc > bb && bb + cc > aa) {
            a = aa;
            b = bb;
            c = cc;
        } else {
            cout << "Некоректні сторони, залишаю старі значення.\n";
        }
    }

    void setColor(const char* col) {
        if (col && strlen(col) > 0 && strlen(col) < sizeof(color)) {
            strcpy(color, col);
        } else {
            cout << "Некоректний колір, залишаю старий.\n";
        }
    }

    double getA() const { return a; }
    double getB() const { return b; }
    double getC() const { return c; }
    const char* getColor() const { return color; }

    double perimeter() const {
        return a + b + c;
    }

    double area() const {
        double p = perimeter() / 2.0;
        return sqrt(p * (p - a) * (p - b) * (p - c));
    }

    void print() const {
        cout << "Трикутник: сторони = "
             << a << ", " << b << ", " << c
             << "; колір = " << color << "\n";
        cout << "Периметр = " << perimeter() << "\n";
        cout << "Площа = " << area() << "\n";
    }
};

int main() {
    cout << "Потрібно ввести три сторони та колір трикутника.\n";

    Triangle t1;
    t1.print();

    double aa, bb, cc;
    char col[20];

    cout << "Введіть сторони трикутника (три числа): ";
    cin >> aa >> bb >> cc;
    cout << "Введіть колір одним словом (без пробілів): ";
    cin >> col;

    Triangle t2(aa, bb, cc, col);
    cout << "\nВведений трикутник:\n";
    t2.print();

    srand((unsigned)time(0));
    double x, y, z;
    while (true) {
        x = 1 + rand() % 20;
        y = 1 + rand() % 20;
        z = 1 + rand() % 20;
        if (x + y > z && x + z > y && y + z > x) break;
    }
    Triangle t3(x, y, z, "червоний");
    cout << "\nВипадковий трикутник:\n";
    t3.print();

    return 0;
}

//2.10
#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

class MultiSetRange {
    unsigned int* data;
    int beg;
    int end;
    int codeError;
    static int countObj;

    int size() const { return end - beg; }

public:
    MultiSetRange() {
        beg = 0;
        end = 5;
        codeError = 0;
        data = new unsigned int[size()];
        for (int i = 0; i < size(); ++i) data[i] = 0;
        countObj++;
    }

    MultiSetRange(int e) {
        beg = 0;
        end = (e > 0 ? e : 1);
        codeError = 0;
        data = new unsigned int[size()];
        for (int i = 0; i < size(); ++i) data[i] = 0;
        countObj++;
    }

    MultiSetRange(int b, int e, unsigned int value = 0) {
        if (e <= b) {
            beg = 0;
            end = 0;
            data = nullptr;
            codeError = 1;
        } else {
            beg = b;
            end = e;
            codeError = 0;
            data = new unsigned int[size()];
            for (int i = 0; i < size(); ++i) data[i] = value;
        }
        countObj++;
    }

    MultiSetRange(const MultiSetRange& other) {
        beg = other.beg;
        end = other.end;
        codeError = other.codeError;
        if (other.data && size() > 0) {
            data = new unsigned int[size()];
            for (int i = 0; i < size(); ++i) data[i] = other.data[i];
        } else {
            data = nullptr;
        }
        countObj++;
    }

    MultiSetRange& operator=(const MultiSetRange& other) {
        if (this == &other) return *this;
        if (data) delete[] data;
        beg = other.beg;
        end = other.end;
        codeError = other.codeError;
        if (other.data && size() > 0) {
            data = new unsigned int[size()];
            for (int i = 0; i < size(); ++i) data[i] = other.data[i];
        } else data = nullptr;
        return *this;
    }

    ~MultiSetRange() {
        if (data) delete[] data;
        countObj--;
    }

    void setValue(int x, unsigned int value = 1) {
        if (x < beg || x >= end || data == nullptr) {
            codeError = 2;
            return;
        }
        data[x - beg] = value;
    }

    unsigned int getValue(int x) const {
        if (x < beg || x >= end || data == nullptr) {
            return 0;
        }
        return data[x - beg];
    }

    int getBeg() const { return beg; }
    int getEnd() const { return end; }
    int getCodeError() const { return codeError; }

    static int getCount() { return countObj; }

    void randomFill(int maxCount) {
        if (!data) return;
        for (int i = 0; i < size(); ++i) {
            data[i] = rand() % (maxCount + 1);
        }
    }

    void print() const {
        if (!data) {
            cout << "Порожній об'єкт (помилка створення).\n";
            return;
        }
        cout << "Діапазон [" << beg << "; " << end << ")\n";
        for (int i = 0; i < size(); ++i) {
            int value = beg + i;
            cout << value << " -> " << data[i] << "\n";
        }
    }

    MultiSetRange operator+(const MultiSetRange& other) const {
        int b = beg;
        int e = end;
        if (other.beg != beg || other.end != end) {
            if (other.beg > b) b = other.beg;
            if (other.end < e) e = other.end;
        }
        MultiSetRange res(b, e, 0);
        if (!res.data) return res;
        for (int i = 0; i < res.size(); ++i) {
            int val = b + i;
            unsigned int a1 = getValue(val);
            unsigned int a2 = other.getValue(val);
            res.data[i] = a1 + a2;
        }
        return res;
    }

    MultiSetRange operator-(const MultiSetRange& other) const {
        int b = beg;
        int e = end;
        if (other.beg != beg || other.end != end) {
            if (other.beg > b) b = other.beg;
            if (other.end < e) e = other.end;
        }
        MultiSetRange res(b, e, 0);
        if (!res.data) return res;
        for (int i = 0; i < res.size(); ++i) {
            int val = b + i;
            int a1 = (int)getValue(val);
            int a2 = (int)other.getValue(val);
            int t = a1 - a2;
            if (t < 0) t = 0;
            res.data[i] = (unsigned int)t;
        }
        return res;
    }

    MultiSetRange operator*(unsigned int k) const {
        MultiSetRange res(beg, end, 0);
        if (!data) return res;
        for (int i = 0; i < size(); ++i) {
            res.data[i] = data[i] * k;
        }
        return res;
    }

    unsigned int totalCount() const {
        if (!data) return 0;
        unsigned int s = 0;
        for (int i = 0; i < size(); ++i) s += data[i];
        return s;
    }

    bool operator>(const MultiSetRange& other) const {
        return totalCount() > other.totalCount();
    }

    bool operator<(const MultiSetRange& other) const {
        return totalCount() < other.totalCount();
    }

    bool operator==(const MultiSetRange& other) const {
        return totalCount() == other.totalCount();
    }

    friend ostream& operator<<(ostream& os, const MultiSetRange& m) {
        if (!m.data) {
            os << "Порожній multiset\n";
            return os;
        }
        os << "Діапазон [" << m.beg << "; " << m.end << ")\n";
        for (int i = 0; i < m.size(); ++i) {
            os << (m.beg + i) << ":" << m.data[i] << " ";
        }
        os << "\n";
        return os;
    }

    friend istream& operator>>(istream& is, MultiSetRange& m) {
        if (!m.data) return is;
        cout << "Введіть " << m.size()
             << " значень кратностей для елементів від "
             << m.beg << " до " << (m.end - 1) << ":\n";
        for (int i = 0; i < m.size(); ++i) {
            is >> m.data[i];
        }
        return is;
    }
};

int MultiSetRange::countObj = 0;

int main() {
    srand((unsigned)time(0));
    int b, e;
    cout << "Введіть початок та кінець діапазону (beg end): ";
    cin >> b >> e;

    MultiSetRange A(b, e, 0);
    MultiSetRange B(b, e, 0);

    A.randomFill(3);
    B.randomFill(3);

    cout << "\nМультисет A (заповнений випадково):\n";
    A.print();

    cout << "\nМультисет B (заповнений випадково):\n";
    B.print();

    cout << "\nМожете вручну змінити кратності для A.\n";
    cin >> A;

    cout << "\nОновлений A:\n" << A;

    MultiSetRange C = A + B;
    MultiSetRange D = A - B;
    MultiSetRange E = A * 2;

    cout << "\nA + B:\n" << C;
    cout << "\nA - B (без від'ємних кратностей):\n" << D;
    cout << "\nA * 2:\n" << E;

    cout << "\nСумарна кількість елементів у A: " << A.totalCount() << "\n";
    cout << "Сумарна кількість елементів у B: " << B.totalCount() << "\n";

    if (A > B) cout << "A має більше елементів (з урахуванням кратностей), ніж B.\n";
    else if (A < B) cout << "A має менше елементів (з урахуванням кратностей), ніж B.\n";
    else cout << "A та B мають однакову сумарну кількість елементів.\n";

    cout << "Кількість об'єктів: " << MultiSetRange::getCount() << "\n";

    return 0;
}

//3.2
#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

class Matrix {
    float* data;
    int n;
    int m;
    int codeError;
    static int countMat;

    int index(int i, int j) const {
        return i * m + j;
    }

public:
    Matrix() {
        n = 2;
        m = 2;
        codeError = 0;
        data = new float[n * m];
        for (int i = 0; i < n * m; ++i) data[i] = 0.0f;
        countMat++;
    }

    Matrix(int k) {
        if (k <= 0) k = 1;
        n = k;
        m = k;
        codeError = 0;
        data = new float[n * m];
        for (int i = 0; i < n * m; ++i) data[i] = 0.0f;
        countMat++;
    }

    Matrix(int rows, int cols, float value = 0.0f) {
        if (rows <= 0 || cols <= 0) {
            n = 0;
            m = 0;
            data = nullptr;
            codeError = 1;
        } else {
            n = rows;
            m = cols;
            codeError = 0;
            data = new float[n * m];
            for (int i = 0; i < n * m; ++i) data[i] = value;
        }
        countMat++;
    }

    Matrix(const Matrix& other) {
        n = other.n;
        m = other.m;
        codeError = other.codeError;
        if (other.data && n > 0 && m > 0) {
            data = new float[n * m];
            for (int i = 0; i < n * m; ++i) data[i] = other.data[i];
        } else {
            data = nullptr;
        }
        countMat++;
    }

    Matrix& operator=(const Matrix& other) {
        if (this == &other) return *this;
        if (data) delete[] data;
        n = other.n;
        m = other.m;
        codeError = other.codeError;
        if (other.data && n > 0 && m > 0) {
            data = new float[n * m];
            for (int i = 0; i < n * m; ++i) data[i] = other.data[i];
        } else data = nullptr;
        return *this;
    }

    ~Matrix() {
        if (data) delete[] data;
        countMat--;
    }

    void setElement(int i, int j, float value = 0.0f) {
        if (i < 0 || j < 0 || i >= n || j >= m || !data) {
            codeError = 2;
            return;
        }
        data[index(i, j)] = value;
    }

    float getElement(int i, int j) const {
        if (i < 0 || j < 0 || i >= n || j >= m || !data) {
            return 0.0f;
        }
        return data[index(i, j)];
    }

    int getRows() const { return n; }
    int getCols() const { return m; }
    int getCodeError() const { return codeError; }

    static int getCount() { return countMat; }

    void print() const {
        if (!data || n == 0 || m == 0) {
            cout << "Порожня матриця.\n";
            return;
        }
        cout << "Розміри матриці: " << n << " x " << m << "\n";
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                cout << getElement(i, j) << "\t";
            }
            cout << "\n";
        }
    }

    void randomFill(int minVal, int maxVal) {
        if (!data) return;
        for (int i = 0; i < n * m; ++i) {
            int r = minVal + rand() % (maxVal - minVal + 1);
            data[i] = (float)r;
        }
    }

    Matrix add(const Matrix& other) const {
        if (n != other.n || m != other.m || !data || !other.data) {
            Matrix tmp;
            tmp.codeError = 3;
            return tmp;
        }
        Matrix res(n, m, 0.0f);
        for (int i = 0; i < n * m; ++i) {
            res.data[i] = data[i] + other.data[i];
        }
        return res;
    }

    Matrix sub(const Matrix& other) const {
        if (n != other.n || m != other.m || !data || !other.data) {
            Matrix tmp;
            tmp.codeError = 3;
            return tmp;
        }
        Matrix res(n, m, 0.0f);
        for (int i = 0; i < n * m; ++i) {
            res.data[i] = data[i] - other.data[i];
        }
        return res;
    }

    Matrix mulScalar(float k) const {
        if (!data) {
            Matrix tmp;
            tmp.codeError = 3;
            return tmp;
        }
        Matrix res(n, m, 0.0f);
        for (int i = 0; i < n * m; ++i) {
            res.data[i] = data[i] * k;
        }
        return res;
    }

    float sumElements() const {
        if (!data) return 0.0f;
        float s = 0.0f;
        for (int i = 0; i < n * m; ++i) s += data[i];
        return s;
    }

    bool operator>(const Matrix& other) const {
        return sumElements() > other.sumElements();
    }

    bool operator<(const Matrix& other) const {
        return sumElements() < other.sumElements();
    }

    bool operator==(const Matrix& other) const {
        return sumElements() == other.sumElements();
    }
};

int Matrix::countMat = 0;

int main() {
    srand((unsigned)time(0));
    int n, m;
    cout << "Введіть кількість рядків та стовпців: ";
    cin >> n >> m;

    Matrix A(n, m, 0.0f);
    Matrix B(n, m, 0.0f);

    A.randomFill(-5, 5);
    B.randomFill(-5, 5);

    cout << "\nМатриця A (випадкові значення):\n";
    A.print();

    cout << "\nМатриця B (випадкові значення):\n";
    B.print();

    cout << "\nВведіть елемент, який хочете змінити в A (i j значення): ";
    int i, j;
    float val;
    cin >> i >> j >> val;
    A.setElement(i, j, val);

    cout << "\nОновлена матриця A:\n";
    A.print();

    Matrix C = A.add(B);
    Matrix D = A.sub(B);
    Matrix E = A.mulScalar(2.0f);

    cout << "\nA + B:\n";
    C.print();

    cout << "\nA - B:\n";
    D.print();

    cout << "\nA * 2:\n";
    E.print();

    cout << "\nСума елементів A = " << A.sumElements() << "\n";
    cout << "Сума елементів B = " << B.sumElements() << "\n";

    if (A > B) cout << "Матриця A має більшу суму елементів, ніж B.\n";
    else if (A < B) cout << "Матриця A має меншу суму елементів, ніж B.\n";
    else cout << "Суми елементів матриць A та B рівні.\n";

    cout << "Кількість створених об'єктів: " << Matrix::getCount() << "\n";

    return 0;
}


