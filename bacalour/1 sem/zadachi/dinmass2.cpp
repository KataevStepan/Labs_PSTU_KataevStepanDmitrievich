#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    int size;
    cout << "Введите размер массива: ";
    cin >> size;
    int* arr = new int[size];
    for (int i = 0; i < size; i++)
    {
        arr[i] = rand() % 100 + 1;
    }
    cout << "Создан массив: ";
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
    int sum = 0;
    for (int i = 0; i < size; i++)
    {
        sum += arr[i];
    }
    cout << "Сумма элементов: " << sum << endl;
    delete[] arr;
    return 0;
}