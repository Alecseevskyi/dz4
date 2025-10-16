#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(0));
    vector<double> consumption(24);
    
    // Заполняем потребление по часам
    for (int i = 0; i < 24; i++) {
        consumption[i] = 100 + rand() % 401; // 100-500 кВт·ч
    }
    
    cout << "Потребление по часам: ";
    for_each(consumption.begin(), consumption.end(), [](double c) {
        cout << c << " ";
    });
    cout << endl;
    
    // Суммарное и среднее потребление
    double total = accumulate(consumption.begin(), consumption.end(), 0.0);
    double average = total / consumption.size();
    
    cout << "Суммарное потребление: " << total << " кВт·ч" << endl;
    cout << "Среднее потребление: " << average << " кВт·ч/час" << endl;
    
    // Час пикового потребления
    auto maxIt = max_element(consumption.begin(), consumption.end());
    int peakHour = distance(consumption.begin(), maxIt);
    cout << "Час пикового потребления: " << peakHour << " (" << *maxIt << " кВт·ч)" << endl;
    
    // Отклонения от среднего
    vector<double> deviations(24);
    transform(consumption.begin(), consumption.end(), deviations.begin(), [average](double c) {
        return c - average;
    });
    
    cout << "Отклонения от среднего: ";
    for_each(deviations.begin(), deviations.end(), [](double d) {
        cout << d << " ";
    });
    cout << endl;
    
    // Топ-5 минимальных часов
    vector<double> sorted = consumption;
    sort(sorted.begin(), sorted.end());
    cout << "Топ-5 минимальных часов потребления: ";
    for (int i = 0; i < min(5, (int)sorted.size()); i++) {
        cout << sorted[i] << " ";
    }
    cout << endl;
    
    return 0;
}