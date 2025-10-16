#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(0));
    
    // Температуры: 5 каналов по 30 измерений
    vector<vector<double>> temp(5, vector<double>(30));
    // Давления: 5 каналов по 100 измерений
    vector<vector<double>> pressure(5, vector<double>(100));
    
    // Заполняем случайными данными
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 30; j++) {
            temp[i][j] = 15 + (rand() % 201) / 10.0; // 15.0-35.0°C
        }
        for (int j = 0; j < 100; j++) {
            pressure[i][j] = 1 + (rand() % 100) / 10.0; // 1.0-10.0 бар
        }
    }
    
    // 1. Средняя температура для каждого канала
    vector<double> avgTemp(5);
    for (int i = 0; i < 5; i++) {
        avgTemp[i] = accumulate(temp[i].begin(), temp[i].end(), 0.0) / temp[i].size();
        cout << "Канал " << i+1 << " средняя температура: " << avgTemp[i] << "°C" << endl;
    }
    
    // 2. Минимальное и максимальное давление для каждого канала
    vector<pair<double, double>> pressureMinMax(5);
    for (int i = 0; i < 5; i++) {
        auto minmax = minmax_element(pressure[i].begin(), pressure[i].end());
        pressureMinMax[i] = {*minmax.first, *minmax.second};
        cout << "Канал " << i+1 << " давление: min=" << pressureMinMax[i].first 
             << " бар, max=" << pressureMinMax[i].second << " бар" << endl;
    }
    
    // 3. Разности между соседними измерениями
    vector<vector<double>> tempDiffs(5, vector<double>(29));
    vector<vector<double>> pressureDiffs(5, vector<double>(99));
    
    for (int i = 0; i < 5; i++) {
        transform(temp[i].begin(), temp[i].end() - 1, temp[i].begin() + 1, 
                 tempDiffs[i].begin(), [](double a, double b) { return b - a; });
        
        transform(pressure[i].begin(), pressure[i].end() - 1, pressure[i].begin() + 1,
                 pressureDiffs[i].begin(), [](double a, double b) { return b - a; });
    }
    
    // 4. Канал с наибольшей вариацией температуры
    vector<double> tempRanges(5);
    for (int i = 0; i < 5; i++) {
        auto minmax = minmax_element(temp[i].begin(), temp[i].end());
        tempRanges[i] = *minmax.second - *minmax.first;
    }
    
    auto maxRangeIt = max_element(tempRanges.begin(), tempRanges.end());
    int maxRangeChannel = distance(tempRanges.begin(), maxRangeIt);
    cout << "Канал с наибольшей вариацией температуры: " << maxRangeChannel + 1 
         << " (разность: " << *maxRangeIt << "°C)" << endl;
    
    // 5. Нормализация давлений
    vector<vector<double>> normalizedPressure(5, vector<double>(100));
    for (int i = 0; i < 5; i++) {
        double minP = pressureMinMax[i].first;
        double maxP = pressureMinMax[i].second;
        double range = maxP - minP;
        
        transform(pressure[i].begin(), pressure[i].end(), normalizedPressure[i].begin(),
                 [minP, range](double p) { return (p - minP) / range; });
    }
    
    // 6. Пики давления после нормализации (> 0.9)
    cout << "Пики давления (нормализованные > 0.9):" << endl;
    for (int i = 0; i < 5; i++) {
        cout << "Канал " << i+1 << ": ";
        for_each(normalizedPressure[i].begin(), normalizedPressure[i].end(), [](double p) {
            if (p > 0.9) cout << p << " ";
        });
        cout << endl;
    }
    
    // 7. Канал с максимальной средней температурой
    auto maxAvgTempIt = max_element(avgTemp.begin(), avgTemp.end());
    int maxTempChannel = distance(avgTemp.begin(), maxAvgTempIt);
    cout << "Канал с максимальной средней температурой: " << maxTempChannel + 1 
         << " (" << *maxAvgTempIt << "°C)" << endl;
    
    return 0;
}