#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(0));
    vector<double> speeds(50);

    // Заполняем случайными скоростями от 0 до 180
    for (int i = 0; i < 50; i++) {
        speeds[i] = rand() % 181;
    }

    cout << "Скорости: ";
    for_each(speeds.begin(), speeds.end(), [](double s) {
        cout << s << " ";
        });
    cout << endl;

    // Фильтруем превышения скорости > 120
    vector<double> overSpeed;
    copy_if(speeds.begin(), speeds.end(), back_inserter(overSpeed), [](double s) {
        return s > 120;
        });

    cout << "Превышения скорости (>120): ";
    for_each(overSpeed.begin(), overSpeed.end(), [](double s) {
        cout << s << " ";
        });
    cout << endl;

    // Средняя скорость
    double average = accumulate(speeds.begin(), speeds.end(), 0.0) / speeds.size();
    cout << "Средняя скорость: " << average << endl;

    // Проверяем, все ли скорости > 0
    bool allMoving = all_of(speeds.begin(), speeds.end(), [](double s) {
        return s > 0;
        });
    cout << "Автомобиль всегда двигался: " << (allMoving ? "ДА" : "НЕТ") << endl;

    // 10 максимальных значений
    vector<double> sorted = speeds;
    sort(sorted.begin(), sorted.end(), greater<double>());
    cout << "Топ-10 скоростей: ";
    for (int i = 0; i < min(10, (int)sorted.size()); i++) {
        cout << sorted[i] << " ";
    }
    cout << endl;

    return 0;
}