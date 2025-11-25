//1
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    int n;
    cout << "Введіть розмір масиву N: ";
    cin >> n;

    if (n <= 0) {
        cout << "Розмір має бути додатним." << endl;
        return 0;
    }

    int *a = new int[n];

    srand(time(0));
    cout << "Початковий масив:" << endl;
    for (int i = 0; i < n; i++) {
        a[i] = rand() % 21 - 10;
        cout << a[i] << " ";
    }
    cout << endl;

    int k = 0;
    for (int i = 0; i < n; i++)
        if (a[i] <= 0)
            a[k++] = a[i];

    cout << "Масив без додатніх елементів:" << endl;
    if (k == 0) {
        cout << "Усі елементи були додатні." << endl;
    } else {
        for (int i = 0; i < k; i++)
            cout << a[i] << " ";
        cout << endl;
    }

    delete[] a;
    return 0;
}

//2
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    int n;
    cout << "Введіть розмір масиву N: ";
    cin >> n;

    if (n <= 0) {
        cout << "Розмір має бути додатним." << endl;
        return 0;
    }

    int *a = new int[n];

    srand(time(0));
    cout << "Масив A:" << endl;
    for (int i = 0; i < n; i++) {
        a[i] = rand() % 21 - 10;
        cout << a[i] << " ";
    }
    cout << endl;

    int pos = -1;
    for (int i = 0; i < n; i++)
        if (a[i] % 2 == 0) {
            pos = i;
            break;
        }

    if (pos == -1) {
        cout << "Парних елементів немає." << endl;
        return 0;
    }

    int mn = 0;
    bool found = false;

    for (int i = pos + 1; i < n; i++) {
        if (a[i] > 0) {
            if (!found || a[i] < mn) {
                mn = a[i];
                found = true;
            }
        }
    }

    if (!found) cout << "Після першого парного немає додатніх." << endl;
    else cout << "Мінімальний додатний: " << mn << endl;

    delete[] a;
    return 0;
}

//3 
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    int n;
    cout << "Введіть n (1..200): ";
    cin >> n;

    int size = 2 * n;
    int *a = new int[size];

    srand(time(0));
    cout << "A(2n): ";
    for (int i = 0; i < size; i++) {
        a[i] = rand() % 41 - 20;
        cout << a[i] << " ";
    }
    cout << endl;

    int mx = (a[0] < a[size - 1]) ? a[0] : a[size - 1];

    for (int i = 1; i < n; i++) {
        int j = size - 1 - i;
        int mn = (a[i] < a[j]) ? a[i] : a[j];
        if (mn > mx) mx = mn;
    }

    cout << "Результат: " << mx << endl;

    delete[] a;
    return 0;
}
