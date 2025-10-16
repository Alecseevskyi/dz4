#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(0));
    vector<double> consumption(30);
    
    // Заполняем случайными значениями потребления
    for (int i = 0; i < 30; i++) {
        consumption[i] = 50 + rand() % 151; // от 50 до 200 кВт·ч
    }
    
    cout << "Потребление за 30 дней: ";
    for_each(consumption.begin(), consumption.end(), [](double c) {
        cout << c << " ";
    });
    cout << endl;
    
    // Общее потребление
    double total = accumulate(consumption.begin(), consumption.end(), 0.0);
    cout << "Общее потребление за месяц: " << total << " кВт·ч" << endl;
    
    // Среднесуточное
    double average = total / consumption.size();
    cout << "Среднесуточное потребление: " << average << " кВт·ч" << endl;
    
    // Дни с макс и мин потреблением
    auto minmax = minmax_element(consumption.begin(), consumption.end());
    int minDay = distance(consumption.begin(), minmax.first) + 1;
    int maxDay = distance(consumption.begin(), minmax.second) + 1;
    
    cout << "День с минимальным потреблением: " << minDay << " (" << *minmax.first << " кВт·ч)" << endl;
    cout << "День с максимальным потреблением: " << maxDay << " (" << *minmax.second << " кВт·ч)" << endl;
    
    // Пиковые дни (> среднего на 20%)
    vector<double> peakDays;
    copy_if(consumption.begin(), consumption.end(), back_inserter(peakDays), [average](double c) {
        return c > average * 1.2;
    });
    
    cout << "Пиковые дни (> среднего на 20%): ";
    for_each(peakDays.begin(), peakDays.end(), [](double c) {
        cout << c << " ";
    });
    cout << endl;
    
    return 0;
}