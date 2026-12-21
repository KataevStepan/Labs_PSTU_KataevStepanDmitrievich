#include <iostream>
#include <clocale>
using namespace std;

void printPoint(double x = 0, double y = 0, double z = 0)
{
    cout << "Координаты точки: (" << x << ", " << y << ", " << z << ")" << endl;  
}

double average(int arr[], int size)
{
    double sum = 0;
    int count = 0;

    for (int i = 1; i < size; i += 2)
    {
        sum += arr[i];
        count++;
    }

    if (count == 0)
        return 0;

    return sum / count;
}

int search(int arr[], int size, int key)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == key)
            return i;
    }

    return -1;
}

int search(double arr[], int size, double key)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == key)
            return i;
    }

    return -1;
}

int search(char arr[], int size, char key)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == key)
            return i;
    }

    return -1;
}

template <typename T>
int Tsearch(T arr[], int size, T key)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == key)
            return i;
    }

    return -1;
}

void printArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;
}

void printArray(double arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;
}

void printArray(char arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;
}

int main()
{
    setlocale(LC_ALL, ".65001");
    cout << "Функция с умалчиваемыми параметрами" << endl;
    // Все параметры заданы явно
    printPoint(2.5, 4.0, 6.5);
    // Все параметры опущены
    printPoint();
    // Часть параметров задана явно
    printPoint(3.0, 5.0);

    cout << endl << "Функция с переменным числом параметров" << endl;
    int a[] = {1, 2, 3, 4};
    int b[] = {1, 2, 3, 4, 5, 6};
    int c[] = {10, 20, 30, 40, 50, 60, 70, 80};

    cout << "Первый массив:";
    printArray(a, 4);
    cout << "Среднее чётных элементов: " << average(a, 4) << endl;
    cout << "Второй массив:";
    printArray(b, 6);
    cout << "Среднее чётных элементов: " << average(b, 6) << endl;
    cout << "Третий массив:";
    printArray(c, 8);
    cout << "Среднее чётных элементов: " << average(c, 8) << endl;

    cout << endl << "Перегруженные функции" << endl;
    int d[] = {1, 3, 5, 7, 9};
    double e[] = {1.1, 2.2, 3.3, 4.4, 5.5};
    char f[] = {'a', 'c', 'e', 'g', 'i'};

    cout << "Массив int: ";
    printArray(d, 5);
    cout << "Номер числа 5: " << search(d, 5, 5) + 1 << endl;
    cout << "Массив double: ";
    printArray(e, 5);
    cout << "Номер числа 3.3: " << search(e, 5, 3.3) + 1 << endl;
    cout << "Массив char: ";
    printArray(f, 5);
    cout << "Номер символа 'g': " << search(f, 5, 'g') + 1 << endl;

    cout << endl << "Шаблон функции" << endl;
    cout << "Массив int: ";
    printArray(d, 5);
    cout << "Номер числа 5: " << Tsearch(d, 5, 5) + 1 << endl;
    cout << "Массив double: ";
    printArray(e, 5);
    cout << "Номер числа 3.3: " << Tsearch(e, 5, 3.3) + 1 << endl;
    cout << "Массив char: ";
    printArray(f, 5);
    cout << "Номер символа 'g': " << Tsearch(f, 5, 'g') + 1 << endl;
         
    return 0;
}