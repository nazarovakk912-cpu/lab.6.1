#include "Array.h"
#include <iostream>
#include <ctime>
#include <cmath>
#include <cstdlib>

using namespace std;

Array processArray(const double* arr, int n) {
    double sum_abs = 0;
    double sum = 0;

    // Обчислюємо суму та суму за модулем
    for (int i = 0; i < n; i++) {
        sum_abs += abs(arr[i]);
        sum += arr[i];
    }

    // Середнє арифметичне за абсолютною величиною та звичайне середнє
    double mean_abs = (n > 0) ? (sum_abs / n) : 0;
    double mean = (n > 0) ? (sum / n) : 0;

    // Створюємо об'єкт нашого контейнера
    Array result;
    result.clear(); // Обнуляємо Count, щоб масив заповнювався "з нуля" через push_back

    int positive_count = 0;

    for (int i = 0; i < n; i++) {
        double val = arr[i];

        // Якщо число додатне, збільшуємо лічильник
        if (val > 0) {
            positive_count++;
            // Кожне третє додатне замінюємо середнім арифметичним
            if (positive_count % 3 == 0) {
                val = mean;
            }
        }
        // Заповнюємо наш динамічний масив-результат
        result.push_back(val);
    }

    // Дописуємо в кінець суму і середнє за абсолютною величиною
    result.push_back(sum_abs);
    result.push_back(mean_abs);

    return result; // Повертаємо динамічний масив зростаючої довжини
}

int main()
{
    srand((unsigned)time(NULL));

    int n;
    cout << "Enter array size (n): ";
    if (!(cin >> n) || n <= 0) {
        cout << "Invalid size!" << endl;
        return 1;
    }

    // 1. Створення і заповнення звичайного масиву як аргументу
    double* regular_arr = new double[n];
    cout << "\nOriginal array (-50 to +50): \n";
    for (int i = 0; i < n; i++) {
        regular_arr[i] = -50 + rand() % 101; // випадкові числа від -50 до +50
        cout << regular_arr[i] << " ";
    }
    cout << endl;

    // 2. Обробка масиву через функцію (Варіант 20)
    Array custom_arr = processArray(regular_arr, n);

    // 3. Вивід результату
    cout << "\nResult Array (with modified 3rd positives and appended stats): \n";
    cout << custom_arr << endl;

    // Звільнення пам'яті
    delete[] regular_arr;

    cin.get();
    cin.get();
    return 0;
}