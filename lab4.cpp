//1 
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

class VectorULong {
    unsigned long* data;
    int size;
    int State;
    static int count;
public:
    VectorULong() {
        size = 1;
        data = new unsigned long[1];
        data[0] = 0;
        State = 0;
        count++;
    }

    VectorULong(int n) {
        if (n <= 0) {
            size = 1;
            data = new unsigned long[1];
            data[0] = 0;
            State = 1;
        } else {
            size = n;
            data = new unsigned long[size];
            for (int i = 0; i < size; i++) data[i] = 0;
            State = 0;
        }
        count++;
    }

    VectorULong(int n, unsigned long val) {
        if (n <= 0) {
            size = 1;
            data = new unsigned long[1];
            data[0] = 0;
            State = 1;
        } else {
            size = n;
            data = new unsigned long[size];
            for (int i = 0; i < size; i++) data[i] = val;
            State = 0;
        }
        count++;
    }

    VectorULong(const VectorULong& v) {
        size = v.size;
        State = v.State;
        data = new unsigned long[size];
        for (int i = 0; i < size; i++) data[i] = v.data[i];
        count++;
    }

    ~VectorULong() {
        delete[] data;
        count--;
    }

    static int getCount() {
        return count;
    }

    int getSize() const { return size; }
    int getState() const { return State; }

    unsigned long& operator[](int i) {
        if (i < 0 || i >= size) {
            State = 2;
            return data[size - 1];
        }
        return data[i];
    }

    const unsigned long& operator[](int i) const {
        if (i < 0 || i >= size) {
            return data[size - 1];
        }
        return data[i];
    }

    VectorULong& operator=(const VectorULong& v) {
        if (this == &v) return *this;
        delete[] data;
        size = v.size;
        State = v.State;
        data = new unsigned long[size];
        for (int i = 0; i < size; i++) data[i] = v.data[i];
        return *this;
    }

    VectorULong& operator+=(const VectorULong& v) {
        int n = (size < v.size) ? size : v.size;
        for (int i = 0; i < n; i++) data[i] += v.data[i];
        return *this;
    }

    VectorULong& operator-=(const VectorULong& v) {
        int n = (size < v.size) ? size : v.size;
        for (int i = 0; i < n; i++) data[i] -= v.data[i];
        return *this;
    }

    VectorULong& operator*=(unsigned long k) {
        for (int i = 0; i < size; i++) data[i] *= k;
        return *this;
    }

    VectorULong& operator/=(unsigned long k) {
        if (k == 0) {
            State = 3;
            return *this;
        }
        for (int i = 0; i < size; i++) data[i] /= k;
        return *this;
    }

    VectorULong& operator%=(unsigned long k) {
        if (k == 0) {
            State = 3;
            return *this;
        }
        for (int i = 0; i < size; i++) data[i] %= k;
        return *this;
    }

    VectorULong& operator|=(const VectorULong& v) {
        int n = (size < v.size) ? size : v.size;
        for (int i = 0; i < n; i++) data[i] |= v.data[i];
        return *this;
    }

    VectorULong& operator^=(const VectorULong& v) {
        int n = (size < v.size) ? size : v.size;
        for (int i = 0; i < n; i++) data[i] ^= v.data[i];
        return *this;
    }

    VectorULong& operator&=(const VectorULong& v) {
        int n = (size < v.size) ? size : v.size;
        for (int i = 0; i < n; i++) data[i] &= v.data[i];
        return *this;
    }

    VectorULong operator+(const VectorULong& v) const {
        int n = (size < v.size) ? size : v.size;
        VectorULong r(n, 0);
        for (int i = 0; i < n; i++) r.data[i] = data[i] + v.data[i];
        return r;
    }

    VectorULong operator-(const VectorULong& v) const {
        int n = (size < v.size) ? size : v.size;
        VectorULong r(n, 0);
        for (int i = 0; i < n; i++) r.data[i] = data[i] - v.data[i];
        return r;
    }

    VectorULong operator*(unsigned long k) const {
        VectorULong r(size, 0);
        for (int i = 0; i < size; i++) r.data[i] = data[i] * k;
        return r;
    }

    VectorULong operator/(unsigned long k) const {
        VectorULong r(size, 0);
        if (k == 0) return r;
        for (int i = 0; i < size; i++) r.data[i] = data[i] / k;
        return r;
    }

    VectorULong operator%(unsigned long k) const {
        VectorULong r(size, 0);
        if (k == 0) return r;
        for (int i = 0; i < size; i++) r.data[i] = data[i] % k;
        return r;
    }

    VectorULong operator|(const VectorULong& v) const {
        int n = (size < v.size) ? size : v.size;
        VectorULong r(n, 0);
        for (int i = 0; i < n; i++) r.data[i] = data[i] | v.data[i];
        return r;
    }

    VectorULong operator^(const VectorULong& v) const {
        int n = (size < v.size) ? size : v.size;
        VectorULong r(n, 0);
        for (int i = 0; i < n; i++) r.data[i] = data[i] ^ v.data[i];
        return r;
    }

    VectorULong operator&(const VectorULong& v) const {
        int n = (size < v.size) ? size : v.size;
        VectorULong r(n, 0);
        for (int i = 0; i < n; i++) r.data[i] = data[i] & v.data[i];
        return r;
    }

    VectorULong& operator++() {
        for (int i = 0; i < size; i++) data[i]++;
        return *this;
    }

    VectorULong operator++(int) {
        VectorULong tmp(*this);
        ++(*this);
        return tmp;
    }

    VectorULong& operator--() {
        for (int i = 0; i < size; i++) data[i]--;
        return *this;
    }

    VectorULong operator--(int) {
        VectorULong tmp(*this);
        --(*this);
        return tmp;
    }

    bool operator!() const {
        return (size != 0);
    }

    VectorULong operator~() const {
        VectorULong r(size, 0);
        for (int i = 0; i < size; i++) r.data[i] = ~data[i];
        return r;
    }

    VectorULong operator-() const {
        VectorULong r(size, 0);
        for (int i = 0; i < size; i++) {
            long t = -(long)data[i];
            if (t < 0) r.data[i] = (unsigned long)t;
            else r.data[i] = (unsigned long)t;
        }
        return r;
    }

    bool operator==(const VectorULong& v) const {
        int n = (size < v.size) ? size : v.size;
        for (int i = 0; i < n; i++)
            if (data[i] != v.data[i]) return false;
        return true;
    }

    bool operator!=(const VectorULong& v) const {
        return !(*this == v);
    }

    bool operator>(const VectorULong& v) const {
        int n = (size < v.size) ? size : v.size;
        for (int i = 0; i < n; i++)
            if (data[i] <= v.data[i]) return false;
        return true;
    }

    bool operator>=(const VectorULong& v) const {
        int n = (size < v.size) ? size : v.size;
        for (int i = 0; i < n; i++)
            if (data[i] < v.data[i]) return false;
        return true;
    }

    bool operator<(const VectorULong& v) const {
        int n = (size < v.size) ? size : v.size;
        for (int i = 0; i < n; i++)
            if (data[i] >= v.data[i]) return false;
        return true;
    }

    bool operator<=(const VectorULong& v) const {
        int n = (size < v.size) ? size : v.size;
        for (int i = 0; i < n; i++)
            if (data[i] > v.data[i]) return false;
        return true;
    }

    unsigned long operator()() const {
        unsigned long s = 0;
        for (int i = 0; i < size; i++) s += data[i];
        return s;
    }

    void operator()(unsigned long value) {
        for (int i = 0; i < size; i++) data[i] = value;
    }

    friend istream& operator>>(istream& is, VectorULong& v) {
        cout << "Введіть розмір вектора: ";
        int n;
        is >> n;
        delete[] v.data;
        if (n <= 0) {
            v.size = 1;
            v.data = new unsigned long[1];
            v.data[0] = 0;
            v.State = 1;
            return is;
        }
        v.size = n;
        v.data = new unsigned long[v.size];
        cout << "Заповнення: 1 - з клавіатури, 2 - випадкові числа: ";
        int mode;
        is >> mode;
        if (mode == 1) {
            cout << "Введіть " << v.size << " елементів типу unsigned long:\n";
            for (int i = 0; i < v.size; i++) is >> v.data[i];
        } else {
            srand(time(0));
            for (int i = 0; i < v.size; i++)
                v.data[i] = rand() % 100;
        }
        v.State = 0;
        return is;
    }

    friend ostream& operator<<(ostream& os, const VectorULong& v) {
        os << "[";
        for (int i = 0; i < v.size; i++) {
            os << v.data[i];
            if (i + 1 < v.size) os << " ";
        }
        os << "]";
        return os;
    }
};

int VectorULong::count = 0;

int main() {

    VectorULong a;
    cout << "Початковий вектор a: " << a << endl;

    VectorULong b(5, 3);
    cout << "Вектор b(5,3): " << b << endl;

    VectorULong c = b;
    cout << "Копія c=b: " << c << endl;

    ++b;
    cout << "Після ++b: " << b << endl;

    VectorULong d = ~b;
    cout << "d = ~b: " << d << endl;

    VectorULong e;
    cin >> e;
    cout << "Ви ввели e: " << e << endl;

    VectorULong f = e * 2;
    cout << "f = e * 2: " << f << endl;

    cout << "Кількість об'єктів: "
         << VectorULong::getCount() << endl;

    return 0;
}

//2 
#include <iostream>
#include <cstring>
using namespace std;

struct Book {
    int invNum;
    char title[80];
};

class BookAssoc {
    Book* arr;
    int size;
    int codeError;
public:
    BookAssoc() {
        arr = 0;
        size = 0;
        codeError = 0;
    }

    BookAssoc(int n) {
        size = n;
        if (size > 0) {
            arr = new Book[size];
        } else {
            arr = 0;
            codeError = 1;
        }
    }

    ~BookAssoc() {
        delete[] arr;
    }

    int getCodeError() const { return codeError; }

    Book& operator[](int inv) {
        for (int i = 0; i < size; i++)
            if (arr[i].invNum == inv) {
                codeError = 0;
                return arr[i];
            }
        codeError = 2;
        return arr[0];
    }

    Book& operator()(int index) {
        if (index < 0 || index >= size) {
            codeError = 3;
            return arr[size - 1];
        }
        codeError = 0;
        return arr[index];
    }

    friend istream& operator>>(istream& is, BookAssoc& ba) {
        cout << "Введіть кількість книг: ";
        is >> ba.size;
        delete[] ba.arr;
        if (ba.size <= 0) {
            ba.arr = 0;
            ba.codeError = 1;
            return is;
        }
        ba.arr = new Book[ba.size];
        ba.codeError = 0;
        for (int i = 0; i < ba.size; i++) {
            cout << "Книга #" << i + 1 << ":\n";
            cout << " Інвентарний номер: ";
            is >> ba.arr[i].invNum;
            is.ignore();
            cout << " Назва: ";
            is.getline(ba.arr[i].title, 80);
        }
        return is;
    }

    friend ostream& operator<<(ostream& os, const BookAssoc& ba) {
        for (int i = 0; i < ba.size; i++) {
            os << "Інв.№: " << ba.arr[i].invNum
               << "  Назва: " << ba.arr[i].title << "\n";
        }
        return os;
    }
};

int main() {

    BookAssoc lib;
    cin >> lib;

    cout << "\nСписок книг:\n";
    cout << lib << endl;

    int inv;
    cout << "Введіть інвентарний номер для пошуку: ";
    cin >> inv;

    Book& b = lib[inv];
    if (lib.getCodeError() == 0) {
        cout << "Знайдено: " << b.title << endl;
    } else {
        cout << "Книгу не знайдено.\n";
    }

    return 0;
}


//3 
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

class VectorULong {
    unsigned long* data;
    int size;
    int State;
public:
    VectorULong() {
        size = 1;
        data = new unsigned long[1];
        data[0] = 0;
        State = 0;
    }

    VectorULong(int n) {
        if (n <= 0) {
            size = 1;
            data = new unsigned long[1];
            data[0] = 0;
            State = 1;
        } else {
            size = n;
            data = new unsigned long[size];
            for (int i = 0; i < size; i++) data[i] = 0;
            State = 0;
        }
    }

    VectorULong(int n, unsigned long val) {
        if (n <= 0) {
            size = 1;
            data = new unsigned long[1];
            data[0] = 0;
            State = 1;
        } else {
            size = n;
            data = new unsigned long[size];
            for (int i = 0; i < size; i++) data[i] = val;
            State = 0;
        }
    }

    VectorULong(const VectorULong& v) {
        size = v.size;
        State = v.State;
        data = new unsigned long[size];
        for (int i = 0; i < size; i++) data[i] = v.data[i];
    }

    ~VectorULong() {
        delete[] data;
    }

    int getSize() const { return size; }
    int getState() const { return State; }

    unsigned long& operator[](int i) {
        if (i < 0 || i >= size) {
            State = 2;
            return data[size - 1];
        }
        return data[i];
    }

    const unsigned long& operator[](int i) const {
        if (i < 0 || i >= size) {
            return data[size - 1];
        }
        return data[i];
    }

    VectorULong& operator=(const VectorULong& v) {
        if (this == &v) return *this;
        delete[] data;
        size = v.size;
        State = v.State;
        data = new unsigned long[size];
        for (int i = 0; i < size; i++) data[i] = v.data[i];
        return *this;
    }

    VectorULong& operator+=(const VectorULong& v) {
        int n = (size < v.size) ? size : v.size;
        for (int i = 0; i < n; i++) data[i] += v.data[i];
        return *this;
    }

    VectorULong& operator-=(const VectorULong& v) {
        int n = (size < v.size) ? size : v.size;
        for (int i = 0; i < n; i++) data[i] -= v.data[i];
        return *this;
    }

    VectorULong& operator*=(unsigned long k) {
        for (int i = 0; i < size; i++) data[i] *= k;
        return *this;
    }

    VectorULong& operator/=(unsigned long k) {
        if (k == 0) return *this;
        for (int i = 0; i < size; i++) data[i] /= k;
        return *this;
    }

    VectorULong& operator%=(unsigned long k) {
        if (k == 0) return *this;
        for (int i = 0; i < size; i++) data[i] %= k;
        return *this;
    }

    VectorULong operator+(const VectorULong& v) const {
        int n = (size < v.size) ? size : v.size;
        VectorULong r(n, 0);
        for (int i = 0; i < n; i++) r[i] = data[i] + v.data[i];
        return r;
    }

    VectorULong operator-(const VectorULong& v) const {
        int n = (size < v.size) ? size : v.size;
        VectorULong r(n, 0);
        for (int i = 0; i < n; i++) r[i] = data[i] - v.data[i];
        return r;
    }

    VectorULong operator*(unsigned long k) const {
        VectorULong r(size, 0);
        for (int i = 0; i < size; i++) r[i] = data[i] * k;
        return r;
    }

    void randomFill(unsigned long maxVal = 9) {
        for (int i = 0; i < size; i++)
            data[i] = rand() % (maxVal + 1);
    }
};

class MatrixULong {
protected:
    VectorULong* ULongArray;
    int n;
    int size;
    int codeError;
    static int num_matrix;
public:
    MatrixULong() {
        ULongArray = nullptr;
        n = 0;
        size = 0;
        codeError = 0;
        num_matrix++;
    }

    MatrixULong(int sz) {
        n = sz;
        size = sz;
        codeError = 0;
        ULongArray = new VectorULong[n];
        for (int i = 0; i < n; i++) {
            ULongArray[i] = VectorULong(size, 0);
            ULongArray[i][i] = 1;
        }
        num_matrix++;
    }

    MatrixULong(int rows, int cols) {
        n = rows;
        size = cols;
        codeError = 0;
        if (n <= 0 || size <= 0) {
            ULongArray = nullptr;
            codeError = 1;
        } else {
            ULongArray = new VectorULong[n];
            for (int i = 0; i < n; i++)
                ULongArray[i] = VectorULong(size, 0);
        }
        num_matrix++;
    }

    MatrixULong(int rows, int cols, unsigned long val) {
        n = rows;
        size = cols;
        codeError = 0;
        if (n <= 0 || size <= 0) {
            ULongArray = nullptr;
            codeError = 1;
        } else {
            ULongArray = new VectorULong[n];
            for (int i = 0; i < n; i++)
                ULongArray[i] = VectorULong(size, val);
        }
        num_matrix++;
    }

    MatrixULong(const MatrixULong& m) {
        n = m.n;
        size = m.size;
        codeError = m.codeError;
        if (n > 0 && size > 0 && m.ULongArray) {
            ULongArray = new VectorULong[n];
            for (int i = 0; i < n; i++)
                ULongArray[i] = m.ULongArray[i];
        } else {
            ULongArray = nullptr;
        }
        num_matrix++;
    }

    ~MatrixULong() {
        delete[] ULongArray;
        num_matrix--;
    }

    int getN() const { return n; }
    int getSize() const { return size; }
    int getCodeError() const { return codeError; }
    static int getNumMatrix() { return num_matrix; }

    MatrixULong& operator=(const MatrixULong& m) {
        if (this == &m) return *this;
        delete[] ULongArray;
        n = m.n;
        size = m.size;
        codeError = m.codeError;
        if (n > 0 && size > 0 && m.ULongArray) {
            ULongArray = new VectorULong[n];
            for (int i = 0; i < n; i++)
                ULongArray[i] = m.ULongArray[i];
        } else {
            ULongArray = nullptr;
        }
        return *this;
    }

    VectorULong& operator[](int i) {
        if (i < 0 || i >= n) {
            codeError = 2;
            return ULongArray[n - 1];
        }
        return ULongArray[i];
    }

    const VectorULong& operator[](int i) const {
        return ULongArray[i];
    }

    MatrixULong& operator++() {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < size; j++)
                ULongArray[i][j]++;
        return *this;
    }

    MatrixULong operator++(int) {
        MatrixULong tmp(*this);
        ++(*this);
        return tmp;
    }

    MatrixULong& operator--() {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < size; j++)
                ULongArray[i][j]--;
        return *this;
    }

    MatrixULong operator--(int) {
        MatrixULong tmp(*this);
        --(*this);
        return tmp;
    }

    bool operator!() const {
        return (n != 0 && size != 0);
    }

    MatrixULong operator~() const {
        MatrixULong r(n, size, 0);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < size; j++)
                r[i][j] = ~ULongArray[i][j];
        return r;
    }

    MatrixULong operator-() const {
        MatrixULong r(n, size, 0);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < size; j++) {
                long t = -(long)ULongArray[i][j];
                r[i][j] = (unsigned long)t;
            }
        return r;
    }

    MatrixULong operator+(const MatrixULong& m) const {
        int rn = (n < m.n) ? n : m.n;
        int cn = (size < m.size) ? size : m.size;
        MatrixULong r(rn, cn, 0);
        for (int i = 0; i < rn; i++)
            r[i] = ULongArray[i] + m.ULongArray[i];
        return r;
    }

    MatrixULong operator-(const MatrixULong& m) const {
        int rn = (n < m.n) ? n : m.n;
        int cn = (size < m.size) ? size : m.size;
        MatrixULong r(rn, cn, 0);
        for (int i = 0; i < rn; i++)
            r[i] = ULongArray[i] - m.ULongArray[i];
        return r;
    }

    MatrixULong operator*(unsigned long k) const {
        MatrixULong r(n, size, 0);
        for (int i = 0; i < n; i++)
            r[i] = ULongArray[i] * k;
        return r;
    }

    MatrixULong operator/(unsigned long k) const {
        MatrixULong r(n, size, 0);
        if (k == 0) return r;
        for (int i = 0; i < n; i++) {
            VectorULong temp = ULongArray[i];
            temp /= k;
            r[i] = temp;
        }
        return r;
    }

    MatrixULong operator%(unsigned long k) const {
        MatrixULong r(n, size, 0);
        if (k == 0) return r;
        for (int i = 0; i < n; i++) {
            VectorULong temp = ULongArray[i];
            temp %= k;
            r[i] = temp;
        }
        return r;
    }

    MatrixULong& operator+=(const MatrixULong& m) {
        int rn = (n < m.n) ? n : m.n;
        for (int i = 0; i < rn; i++)
            ULongArray[i] += m.ULongArray[i];
        return *this;
    }

    MatrixULong& operator-=(const MatrixULong& m) {
        int rn = (n < m.n) ? n : m.n;
        for (int i = 0; i < rn; i++)
            ULongArray[i] -= m.ULongArray[i];
        return *this;
    }

    MatrixULong& operator*=(unsigned long k) {
        for (int i = 0; i < n; i++)
            ULongArray[i] *= k;
        return *this;
    }

    MatrixULong& operator/=(unsigned long k) {
        if (k == 0) return *this;
        for (int i = 0; i < n; i++)
            ULongArray[i] /= k;
        return *this;
    }

    MatrixULong& operator%=(unsigned long k) {
        if (k == 0) return *this;
        for (int i = 0; i < n; i++)
            ULongArray[i] %= k;
        return *this;
    }

    bool operator==(const MatrixULong& m) const {
        int rn = (n < m.n) ? n : m.n;
        int cn = (size < m.size) ? size : m.size;
        for (int i = 0; i < rn; i++) {
            for (int j = 0; j < cn; j++) {
                if (ULongArray[i][j] != m.ULongArray[i][j])
                    return false;
            }
        }
        return true;
    }

    bool operator!=(const MatrixULong& m) const {
        return !(*this == m);
    }

    void randomFill(unsigned long maxVal = 9) {
        for (int i = 0; i < n; i++)
            ULongArray[i].randomFill(maxVal);
    }

    friend ostream& operator<<(ostream& os, const MatrixULong& M) {
        for (int i = 0; i < M.n; i++) {
            for (int j = 0; j < M.size; j++)
                os << M.ULongArray[i][j] << " ";
            os << "\n";
        }
        return os;
    }
};

int MatrixULong::num_matrix = 0;

int main() {
    srand(time(0));

    int n, m;
    cout << "Введіть розміри матриці n m: ";
    cin >> n >> m;

    MatrixULong A(n, m, 0);
    A.randomFill(9);

    cout << "Матриця A:\n" << A << endl;

    MatrixULong B(n, m, 1);
    cout << "Матриця B (усі елементи = 1):\n" << B << endl;

    MatrixULong C = A + B;
    cout << "C = A + B:\n" << C << endl;

    ++A;
    cout << "Після ++A:\n" << A << endl;

    cout << "Кількість створених матриць: "
         << MatrixULong::getNumMatrix() << endl;

    return 0;
}
