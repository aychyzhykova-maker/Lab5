#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
using namespace std;


// ============================================================
//  Допоміжні функції: безпечний ввід з консолі
// ============================================================

// Скидає помилку вводу і викидає з буфера все, що залишилось у рядку.
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Просить ввести ціле число, поки користувач не введе коректне
// значення в межах від minValue до maxValue.
int readInt(const char* message, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value && value >= minValue && value <= maxValue) {
            return value;
        }
        cout << "Помилка! Введіть ціле число від "
             << minValue << " до " << maxValue << endl;
        clearInput();
    }
}

// Те саме, але для дійсних чисел.
double readDouble(const char* message, double minValue, double maxValue) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value && value >= minValue && value <= maxValue) {
            return value;
        }
        cout << "Помилка! Введіть дійсне число від "
             << minValue << " до " << maxValue << endl;
        clearInput();
    }
}

// Факторіал k! (тип double, щоб влізли великі значення).
double factorial(int k) {
    double result = 1;
    for (int i = 2; i <= k; i++) {
        result *= i;
    }
    return result;
}


// ============================================================
//  Завдання 1 (варіант 12): жовта фігура
// ============================================================
// Жовта фігура - частина круга радіуса r з центром у точці (r; r).
// Це сектор від 135° до 270°. Точка (x; y) належить фігурі,
// якщо виконуються ВСІ три умови:
//   1) вона всередині круга;
//   2) вона лівіше вертикального діаметра (x <= r);
//   3) вона нижче діагоналі x + y = 2r.
bool isInYellowFigure(double x, double y, double r) {
    double dx = x - r;                       // відстань до центру по x
    double dy = y - r;                       // відстань до центру по y

    bool insideCircle   = dx * dx + dy * dy <= r * r;
    bool leftOfVertical = x <= r;
    bool belowDiagonal  = x + y <= 2 * r;

    return insideCircle && leftOfVertical && belowDiagonal;
}

void task1() {
    const double LIMIT = 1e9;                // межа для координат

    double r = readDouble("Радіус r (> 0): ", 1e-9, LIMIT);
    int n    = readInt("Кількість точок n: ", 1, 1000000);

    int count = 0;                           // скільки точок потрапило у фігуру
    for (int i = 1; i <= n; i++) {
        cout << "Точка " << i << ":" << endl;
        double x = readDouble("  x = ", -LIMIT, LIMIT);
        double y = readDouble("  y = ", -LIMIT, LIMIT);

        if (isInYellowFigure(x, y, r)) {
            cout << "  входить у фігуру" << endl;
            count++;
        } else {
            cout << "  не входить у фігуру" << endl;
        }
    }
    cout << "Кількість точок у фігурі: " << count << endl;
}


// ============================================================
//  Завдання 2 (варіант 23)
// ============================================================
// Сума:  S = sum( (x - k)^(k+1) / k! ),  k = 1..n
// Варіант непарний, тому виводимо кожен 4-й елемент.

// k-й елемент суми.
double task2Element(double x, int k) {
    return pow(x - k, k + 1) / factorial(k);
}

void task2() {
    double x = readDouble("x = ", -1e3, 1e3);
    int n    = readInt("n (натуральне, від 1 до 150): ", 1, 150);

    cout << fixed << setprecision(15);       // 15 знаків після коми

    double sum = 0;
    for (int k = 1; k <= n; k++) {
        double element = task2Element(x, k);
        sum += element;

        if (k % 4 == 0) {                    // кожен 4-й елемент
            cout << "елемент " << k << " = " << element << endl;
        }
    }
    cout << "Сума = " << sum << endl;
}


// ============================================================
//  Завдання 3 (варіант 14): дослідження ряду
// ============================================================
// Ряд:  sum( (x^(2n) + n^x) / n! ),  n = 1, 2, 3, ...
// Зупиняємо обчислення, якщо:
//   |u| < e  - елементи стали майже нулем, ряд ЗБІГАЄТЬСЯ;
//   |u| > g  - елементи стали завеликими, ряд РОЗБІГАЄТЬСЯ.

// n-й елемент ряду.
double task3Element(double x, int n) {
    return (pow(x, 2 * n) + pow(n, x)) / factorial(n);
}

void task3() {
    const double e = 1E-10;                  // межа для збіжності
    const double g = 1E+5;                   // межа для розбіжності
    const int MAX_N = 170;                   // далі n! не влазить у double

    double x = readDouble("x = ", -50, 50);
    int step = readInt("Крок виведення M (виводимо кожен M-й елемент): ",
                       1, 1000000);

    cout << fixed << setprecision(15);

    double sum = 0;
    for (int n = 1; n <= MAX_N; n++) {
        double u = task3Element(x, n);
        sum += u;

        bool isConverged = fabs(u) < e;
        bool isDiverged  = fabs(u) > g;

        // Показуємо наростаючу суму з кроком M і в момент зупинки.
        if (n % step == 0 || isConverged || isDiverged) {
            cout << "n = " << n << "  u = " << u
                 << "  сума = " << sum << endl;
        }

        if (isConverged) {
            cout << "Ряд збігається, сума = " << sum << endl;
            return;
        }
        if (isDiverged) {
            cout << "Ряд розбігається (|u| > g)" << endl;
            return;
        }
    }
    cout << "Досягнуто ліміт ітерацій, сума = " << sum << endl;
}


// ============================================================
//  Завдання 4: головне меню
// ============================================================
int main() {
    int menu;                                // номер вибраного пункту
    do {
        cout << "\n===== МЕНЮ =====" << endl;
        cout << "1  - Завдання 1 (точки у фігурі)" << endl;
        cout << "2  - Завдання 2 (сума)" << endl;
        cout << "3  - Завдання 3 (дослідження ряду)" << endl;
        cout << "-1 - Вихід" << endl;

        menu = readInt("Ваш вибір: ", -1000, 1000);

        switch (menu) {
            case 1:  task1(); break;
            case 2:  task2(); break;
            case 3:  task3(); break;
            case -1: cout << "Exit ..." << endl; break;
            default: cout << "Wrong task!" << endl;
        }
    } while (menu != -1);                    // повторюємо, поки не -1

    return 0;
}
