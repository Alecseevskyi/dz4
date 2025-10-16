#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(0));
    vector<double> power(20);

    // Заполняем случайными значениями мощности (могут быть отрицательные - ошибки)
    for (int i = 0; i < 20; i++) {
        power[i] = (rand() % 120 - 10) + (rand() % 100) / 100.0;
    }

    cout << "Измерения мощности: ";
    for_each(power.begin(), power.end(), [](double p) {
        cout << p << " ";
        });
    cout << endl;

    // Удаляем ошибки датчика (< 0)
    power.erase(
        remove_if(power.begin(), power.end(), [](double p) {
            return p < 0;
            }),
        power.end()
    );

    cout << "После удаления ошибок: ";
    for_each(power.begin(), power.end(), [](double p) {
        cout << p << " ";
        });
    cout << endl;

    // Статистика
    auto minmax = minmax_element(power.begin(), power.end());
    double average = accumulate(power.begin(), power.end(), 0.0) / power.size();

    cout << "Минимальная мощность: " << *minmax.first << " кВт" << endl;
    cout << "Максимальная мощность: " << *minmax.second << " кВт" << endl;
    cout << "Средняя мощность: " << average << " кВт" << endl;

    // Проверяем диапазон работы
    bool inRange = all_of(power.begin(), power.end(), [](double p) {
        return p >= 10 && p <= 90;
        });
    cout << "Двигатель всегда в диапазоне 10-90 кВт: " << (inRange ? "ДА" : "НЕТ") << endl;

    // Медиана
    sort(power.begin(), power.end());
    double median = power.size() % 2 == 0 ?
        (power[power.size() / 2 - 1] + power[power.size() / 2]) / 2.0 :
        power[power.size() / 2];
    cout << "Медиана: " << median << " кВт" << endl;

    return 0;
}