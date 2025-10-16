#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(0));
    vector<int> numbers(15);
    
    // Заполняем случайными числами от -50 до 50
    for (int i = 0; i < 15; i++) {
        numbers[i] = rand() % 101 - 50;
    }
    
    cout << "Исходный вектор: ";
    for_each(numbers.begin(), numbers.end(), [](int n) {
        cout << n << " ";
    });
    cout << endl;
    
    // Удаляем отрицательные числа
    auto newEnd = remove_if(numbers.begin(), numbers.end(), [](int n) {
        return n < 0;
    });
    numbers.erase(newEnd, numbers.end());
    
    cout << "После удаления отрицательных: ";
    for_each(numbers.begin(), numbers.end(), [](int n) {
        cout << n << " ";
    });
    cout << endl;
    
    return 0;
}