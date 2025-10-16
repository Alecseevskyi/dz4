#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(0));
    vector<double> fuelLevel(50);

    // Заполняем уровнями топлива (от 0 до 100%)
    double current = 80.0; // начальный уровень
    for (int i = 0; i < 50; i++) {
        fuelLevel[i] = current;
        current -= (rand() % 11) / 10.0; // уменьшаем на 0-1%
        if (current < 0) current = 0;
    }

    cout << "Уровни топлива: ";
    for_each(fuelLevel.begin(), fuelLevel.end(), [](double f) {
        cout << f << " ";
        });
    cout << endl;

    // Минимальный уровень
    double minLevel = *min_element(fuelLevel.begin(), fuelLevel.end());
    double maxLevel = *max_element(fuelLevel.begin(), fuelLevel.end());

    cout << "Минимальный уровень: " << minLevel << "%" << endl;
    cout << "Максимальный уровень: " << maxLevel << "%" << endl;

    // Проверяем падение ниже 5% от максимального
    bool belowThreshold = any_of(fuelLevel.begin(), fuelLevel.end(), [maxLevel](double f) {
        return f < maxLevel * 0.05;
        });
    cout << "Уровень падал ниже 5% от максимального: " << (belowThreshold ? "ДА" : "НЕТ") << endl;

    // Среднее потребление
    double consumption = fuelLevel.front() - fuelLevel.back();
    cout << "Общее потребление: " << consumption << "%" << endl;
    cout << "Среднее потребление за замер: " << consumption / (fuelLevel.size() - 1) << "%" << endl;

    // Медиана
    vector<double> sorted = fuelLevel;
    sort(sorted.begin(), sorted.end());
    double median = sorted.size() % 2 == 0 ?
        (sorted[sorted.size() / 2 - 1] + sorted[sorted.size() / 2]) / 2.0 :
        sorted[sorted.size() / 2];
    cout << "Медиана уровня топлива: " << median << "%" << endl;

    return 0;
}