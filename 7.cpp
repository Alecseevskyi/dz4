#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(0));
    vector<double> temperatures(25);

    // Заполняем случайными температурами от -60 до 60
    for (int i = 0; i < 25; i++) {
        temperatures[i] = (rand() % 121 - 60) + (rand() % 100) / 100.0;
    }

    cout << "Исходные температуры: ";
    for_each(temperatures.begin(), temperatures.end(), [](double t) {
        cout << t << " ";
        });
    cout << endl;

    // Удаляем значения вне диапазона [-50, 50]
    temperatures.erase(
        remove_if(temperatures.begin(), temperatures.end(), [](double t) {
            return t < -50 || t > 50;
            }),
        temperatures.end()
    );

    cout << "После фильтрации: ";
    for_each(temperatures.begin(), temperatures.end(), [](double t) {
        cout << t << " ";
        });
    cout << endl;

    // Статистика
    auto minmax = minmax_element(temperatures.begin(), temperatures.end());
    double average = accumulate(temperatures.begin(), temperatures.end(), 0.0) / temperatures.size();

    cout << "Минимальная температура: " << *minmax.first << endl;
    cout << "Максимальная температура: " << *minmax.second << endl;
    cout << "Средняя температура: " << average << endl;

    // Проверяем, все ли температуры > -10
    bool allAbove = all_of(temperatures.begin(), temperatures.end(), [](double t) {
        return t > -10;
        });
    cout << "Все температуры > -10: " << (allAbove ? "ДА" : "НЕТ") << endl;

    return 0;
}