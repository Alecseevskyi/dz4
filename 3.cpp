#include <iostream>
#include <vector>
#include <algorithm>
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
    
    // Находим максимальный элемент
    auto maxIt = max_element(numbers.begin(), numbers.end(), [](int a, int b) {
        return a < b;
    });
    
    cout << "Максимальный элемент: " << *maxIt << endl;
    cout << "Позиция: " << distance(numbers.begin(), maxIt) << endl;
    
    return 0;
}