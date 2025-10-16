#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<int> numbers(10);

    // Заполняем числами от 1 до 10
    for (int i = 0; i < 10; i++) {
        numbers[i] = i + 1;
    }

    // Выводим с помощью for_each и лямбды
    cout << "Вектор: ";
    for_each(numbers.begin(), numbers.end(), [](int n) {
        cout << n << " ";
        });
    cout << endl;

    return 0;
}