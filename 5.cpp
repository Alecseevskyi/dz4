#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(0));
    vector<int> numbers(20);
    
    // Заполняем случайными числами
    for (int i = 0; i < 20; i++) {
        numbers[i] = rand() % 100;
    }
    
    cout << "Вектор: ";
    for_each(numbers.begin(), numbers.end(), [](int n) {
        cout << n << " ";
    });
    cout << endl;
    
    // Минимальное и максимальное
    auto minmax = minmax_element(numbers.begin(), numbers.end());
    cout << "Минимальное: " << *minmax.first << endl;
    cout << "Максимальное: " << *minmax.second << endl;
    
    // Среднее значение
    double average = accumulate(numbers.begin(), numbers.end(), 0.0) / numbers.size();
    cout << "Среднее: " << average << endl;
    
    // Медиана
    vector<int> sorted = numbers;
    sort(sorted.begin(), sorted.end());
    double median;
    if (sorted.size() % 2 == 0) {
        median = (sorted[sorted.size()/2 - 1] + sorted[sorted.size()/2]) / 2.0;
    } else {
        median = sorted[sorted.size()/2];
    }
    cout << "Медиана: " << median << endl;
    
    return 0;
}