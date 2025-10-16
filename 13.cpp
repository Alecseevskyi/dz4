#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(0));
    vector<double> pressure(50);

    // Заполняем значениями давления с возможными ошибками
    for (int i = 0; i < 50; i++) {
        // 95% нормальных значений, 5% ошибок
        if (rand() % 100 < 95) {
            pressure[i] = 1 + (rand() % 100) / 10.0; // 1.0-10.0 бар
        }
        else {
            pressure[i] = -5 + (rand() % 300) / 10.0; // возможные ошибки
        }
    }

    cout << "Измерения давления: ";
    for_each(pressure.begin(), pressure.end(), [](double p) {
        cout << p << " ";
        });
    cout << endl;

    // Удаляем ошибочные значения
    pressure.erase(
        remove_if(pressure.begin(), pressure.end(), [](double p) {
            return p < 0 || p > 12;
            }),
        pressure.end()
    );

    cout << "После удаления ошибок: ";
    for_each(pressure.begin(), pressure.end(), [](double p) {
        cout << p << " ";
        });
    cout << endl;

    // Статистика
    double average = accumulate(pressure.begin(), pressure.end(), 0.0) / pressure.size();
    auto minmax = minmax_element(pressure.begin(), pressure.end());

    cout << "Среднее давление: " << average << " бар" << endl;
    cout << "Минимальное давление: " << *minmax.first << " бар" << endl;
    cout << "Максимальное давление: " << *minmax.second << " бар" << endl;

    // Значения > 8 бар
    cout << "Значения > 8 бар: ";
    for_each(pressure.begin(), pressure.end(), [](double p) {
        if (p > 8) cout << p << " ";
        });
    cout << endl;

    return 0;
}