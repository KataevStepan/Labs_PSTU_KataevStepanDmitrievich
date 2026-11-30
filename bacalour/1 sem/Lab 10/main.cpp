#include <iostream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, ".65001");
    int n, m, k;
    cout << "Введите количество строк: ";
    cin >> n;
    cout << "Введите количество столбцов: ";
    cin >> m;
    // Создание динамического двумерного массива
    int** A = new int*[n];
    for (int i = 0; i < n; i++) {
        A[i] = new int[m];
    }
    // Заполнение массива
    cout << "Введите элементы массива:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> A[i][j];
        }
    }
    cout << "Введите номер столбца для добавления: ";
    cin >> k;
    if (k < 1 || k > m + 1) {
        cout << "Неверный номер столбца!" << endl;
    }
    else {
        // Создание нового массива с дополнительным столбцом
        int** B = new int*[n];
        for (int i = 0; i < n; i++) {
            B[i] = new int[m + 1];
        }
        // Перенос элементов и добавление нового столбца
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m + 1; j++) {
                if (j == k - 1) {
                    B[i][j] = 0;
                }
                else if (j < k - 1) {
                    B[i][j] = A[i][j];
                }
                else {
                    B[i][j] = A[i][j - 1];
                }
            }
        }
        // Вывод нового массива
        cout << "Массив после добавления столбца:" << endl;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m + 1; j++) {
                cout << B[i][j] << "\t";
            }
            cout << endl;
        }
        // Освобождение памяти нового массива
        for (int i = 0; i < n; i++) {
            delete[] B[i];
        }
        delete[] B;
    }
    // Освобождение памяти исходного массива
    for (int i = 0; i < n; i++) {
        delete[] A[i];
    }
    delete[] A;
    return 0;
}