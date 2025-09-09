#include <iostream>
#include <vector>
#include <utility>
#include <cmath>
#include <iomanip>
#include <locale>

using namespace std;

// Функция для вычисления дискриминанта эллиптической кривой
int calculateDiscriminant(int a, int b, int p) {
    int a3 = (a * a % p) * a % p; // a³ mod p
    int term1 = (4 * a3) % p;

    int b2 = (b * b) % p; // b² mod p
    int term2 = (27 * b2) % p;

    int discriminant = (term1 + term2) % p;
    if (discriminant < 0) discriminant += p;
    return discriminant;
}

// Функция для проверки, является ли кривая несингулярной
bool isNonSingular(int a, int b, int p) {
    return calculateDiscriminant(a, b, p) != 0;
}

// Функция для построения таблицы квадратов по модулю p
vector<pair<int, int>> buildSquaresTable(int p) {
    vector<pair<int, int>> squares;
    for (int y = 0; y < p; y++) {
        int square = (y * y) % p;
        squares.push_back({ y, square });
    }
    return squares;
}

// Функция для модульного возведения в степень
int modPow(int base, int exponent, int mod) {
    int result = 1;
    base = base % mod;
    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = (result * base) % mod;
        }
        exponent = exponent >> 1;
        base = (base * base) % mod;
    }
    return result;
}

// Функция для нахождения всех точек эллиптической кривой
vector<pair<int, int>> findEllipticCurvePoints(int a, int b, int p) {
    vector<pair<int, int>> points;

    // Проверяем, что кривая несингулярная
    if (!isNonSingular(a, b, p)) {
        cout << "Ошибка: Кривая сингулярная! Дискриминант равен 0." << endl;
        return points;
    }

    // Строим таблицу квадратов
    vector<pair<int, int>> squaresTable = buildSquaresTable(p);

    // Для каждого x вычисляем правую часть уравнения
    for (int x = 0; x < p; x++) {
        // Вычисляем x³ + a*x + b mod p
        int x3 = modPow(x, 3, p);
        int ax = (a * x) % p;
        int rhs = (x3 + ax + b) % p;
        if (rhs < 0) rhs += p; // Обеспечиваем неотрицательность

        // Ищем y такие, что y² ≡ rhs mod p
        for (const auto& entry : squaresTable) {
            int y = entry.first;
            int y_square = entry.second;

            if (y_square == rhs) {
                points.push_back({ x, y });
            }
        }
    }

    return points;
}

// Функция для вывода таблицы квадратов
void printSquaresTable(int p, const vector<pair<int, int>>& squaresTable) {
    cout << "Таблица квадратов по модулю " << p << ":" << endl;
    cout << "┌───────┬───────┐" << endl;
    cout << "│   y   │  y²   │" << endl;
    cout << "├───────┼───────┤" << endl;

    for (size_t i = 0; i < squaresTable.size(); i++) {
        if (i > 0 && i % 11 == 0) {
            cout << "├───────┼───────┤" << endl;
        }
        cout << "│ " << setw(5) << squaresTable[i].first << " │ "
            << setw(5) << squaresTable[i].second << " │" << endl;
    }

    cout << "└───────┴───────┘" << endl;
    cout << endl;
}

// Функция для вывода результатов в виде таблицы
void printResults(int a, int b, int p, const vector<pair<int, int>>& points) {
    cout << "══════════════════════════════════════════════════════════" << endl;
    cout << "           АНАЛИЗ ЭЛЛИПТИЧЕСКОЙ КРИВОЙ" << endl;
    cout << "══════════════════════════════════════════════════════════" << endl;

    cout << "Уравнение: y² = x³ + " << a << "x + " << b << " (mod " << p << ")" << endl;
    cout << "Дискриминант: Δ = " << calculateDiscriminant(a, b, p) << " mod " << p << endl;
    cout << "Статус: " << (isNonSingular(a, b, p) ? "НЕСИНГУЛЯРНАЯ" : "СИНГУЛЯРНАЯ") << endl;
    cout << endl;

    // Выводим таблицу квадратов
    vector<pair<int, int>> squaresTable = buildSquaresTable(p);
    printSquaresTable(p, squaresTable);

    cout << "РЕЗУЛЬТАТЫ ПОИСКА ТОЧЕК:" << endl;
    cout << "──────────────────────────────────────────────────────────" << endl;
    cout << "Найдено конечных точек: " << points.size() << endl;
    cout << "Точка на бесконечности: O" << endl;
    cout << "Общий порядок группы: " << points.size() + 1 << endl;
    cout << endl;

    if (points.empty()) {
        cout << "На кривой нет конечных точек." << endl;
        return;
    }

    cout << "СПИСОК ТОЧЕК КРИВОЙ:" << endl;
    cout << "┌───────┬───────┐" << endl;
    cout << "│   x   │   y   │" << endl;
    cout << "├───────┼───────┤" << endl;

    for (size_t i = 0; i < points.size(); i++) {
        cout << "│ " << setw(5) << points[i].first << " │ "
            << setw(5) << points[i].second << " │";

        // Добавляем номер точки для удобства
        if ((i + 1) % 2 == 0) {
            cout << " ← (" << (i + 1) << ")";
        }
        cout << endl;

        // Разделитель после каждых 10 точек
        if ((i + 1) % 10 == 0 && i != points.size() - 1) {
            cout << "├───────┼───────┤" << endl;
        }
    }

    cout << "└───────┴───────┘" << endl;
}

int main() {
    // Устанавливаем русскую локаль
    setlocale(LC_ALL, "RU");

    int a, b, p;

    cout << "══════════════════════════════════════════════════════════" << endl;
    cout << "   ПОИСК ТОЧЕК ЭЛЛИПТИЧЕСКОЙ КРИВОЙ y² = x³ + ax + b mod p" << endl;
    cout << "══════════════════════════════════════════════════════════" << endl;

    // Ввод параметров
    cout << "Введите простое число p: ";
    cin >> p;

    if (p <= 1) {
        cout << "Ошибка: p должно быть простым числом больше 1!" << endl;
        return 1;
    }

    cout << "Введите коэффициент a: ";
    cin >> a;

    cout << "Введите коэффициент b: ";
    cin >> b;

    cout << endl;
    cout << "Вычисление..." << endl;
    cout << endl;

    // Находим точки кривой
    vector<pair<int, int>> points = findEllipticCurvePoints(a, b, p);

    // Выводим результаты
    printResults(a, b, p, points);A

    cout << endl;
    cout << "══════════════════════════════════════════════════════════" << endl;
    cout << "                  ВЫЧИСЛЕНИЕ ЗАВЕРШЕНО" << endl;
    cout << "══════════════════════════════════════════════════════════" << endl;

    return 0;
}