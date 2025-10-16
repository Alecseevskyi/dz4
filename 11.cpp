#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(0));
    vector<double> vibration(50);

    // Заполняем случайными амплитудами вибрации
    for (int i = 0; i < 50; i++) {
        vibration[i] = (rand() % 100) / 10.0; // от 0.0 до 9.9
    }

    cout << "Амплитуды вибрации: ";
    for_each(vibration.begin(), vibration.end(), [](double v) {
        cout << v << " ";
        });
    cout << endl;

    // Удаляем шумы (< 0.1)
    vibration.erase(
        remove_if(vibration.begin(), vibration.end(), [](double v) {
            return v < 0.1;
            }),
        vibration.end()
    );

    cout << "После удаления шумов: ";
    for_each(vibration.begin(), vibration.end(), [](double v) {
        cout << v << " ";
        });
    cout << endl;

    // Статистика
    double average = accumulate(vibration.begin(), vibration.end(), 0.0) / vibration.size();
    double maxAmplitude = *max_element(vibration.begin(), vibration.end());

    cout << "Средняя амплитуда: " << average << endl;
    cout << "Максимальная амплитуда: " << maxAmplitude << endl;

    // Проверяем порог 0.5
    bool allAboveThreshold = all_of(vibration.begin(), vibration.end(), [](double v) {
        return v > 0.5;
        });
    cout << "Все амплитуды > 0.5: " << (allAboveThreshold ? "ДА" : "НЕТ") << endl;

    // 10 наибольших амплитуд
    vector<double> sorted = vibration;
    sort(sorted.begin(), sorted.end(), greater<double>());
    cout << "10 наибольших амплитуд: ";
    for (int i = 0; i < min(10, (int)sorted.size()); i++) {
        cout << sorted[i] << " ";
    }
    cout << endl;

    return 0;
}