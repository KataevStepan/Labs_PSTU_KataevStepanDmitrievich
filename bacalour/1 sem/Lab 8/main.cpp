#include <clocale>
#include <stdio.h>
#include <iostream>
using namespace std;

// Структура "Пациент"
struct Patient
{
    char surname[30];
    char name[30];
    char patronymic[30];
    char address[100];
    int medicalCard;
    char insuranceNumber[30];
};

// Функция поиска пациента по номеру медицинской карты
int findPatient(Patient p[], int n, int cardNumber)
{
    for (int i = 0; i < n; i++)
    {
        if (p[i].medicalCard == cardNumber)
            return i;
    }

    return -1;
}

// Функция формирования двоичного файла
void createFile()
{
    FILE* file = fopen("patients.dat", "wb");

    if (file == NULL)
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    int n;

    cout << "Введите количество пациентов: ";
    cin >> n;

    if (!cin || n < 0 || n > 998)
    {
        cout << "Ошибка ввода количества пациентов!\n";
        fclose(file);
        return;
    }

    for (int i = 0; i < n; i++)
    {
        Patient p = {};

        cout << "\nПациент №" << i + 1 << endl;

        cout << "Фамилия: ";
        cin >> p.surname;

        cout << "Имя: ";
        cin >> p.name;

        cout << "Отчество: ";
        cin >> p.patronymic;

        cin.ignore(1000, '\n');

        cout << "Домашний адрес: ";
        cin.getline(p.address, 100);

        cout << "Номер медицинской карты: ";
        cin >> p.medicalCard;

        cout << "Номер страхового полиса: ";
        cin >> p.insuranceNumber;

        if (fwrite(&p, sizeof(Patient), 1, file) != 1)
        {
            cout << "Ошибка записи в файл!\n";
            fclose(file);
            return;
        }
    }

    fclose(file);
    cout << "\nФайл успешно сформирован!\n";
}

// Функция печати содержимого файла
void printFile()
{
    FILE* file = fopen("patients.dat", "rb");

    if (file == NULL)
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    Patient p;
    int count = 0;

    cout << "\n========== СПИСОК ПАЦИЕНТОВ ==========\n";

    while (fread(&p, sizeof(Patient), 1, file) == 1)
    {
        count++;

        cout << "\nПациент №" << count << endl;
        cout << "Фамилия: " << p.surname << endl;
        cout << "Имя: " << p.name << endl;
        cout << "Отчество: " << p.patronymic << endl;
        cout << "Адрес: " << p.address << endl;
        cout << "Номер медицинской карты: "
             << p.medicalCard << endl;
        cout << "Номер страхового полиса: "
             << p.insuranceNumber << endl;
    }

    if (ferror(file))
        cout << "Ошибка чтения файла!\n";

    if (count == 0 && !ferror(file))
        cout << "Файл пуст.\n";

    fclose(file);
}

// Функция удаления пациента
void deletePatient()
{
    FILE* file = fopen("patients.dat", "rb");

    if (file == NULL)
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    Patient p[1000];
    int n = 0;

    while (n < 1000 &&
           fread(&p[n], sizeof(Patient), 1, file) == 1)
    {
        n++;
    }

    if (ferror(file))
    {
        cout << "Ошибка чтения файла!\n";
        fclose(file);
        return;
    }

    fclose(file);

    int cardNumber;

    cout << "\nВведите номер медицинской карты для удаления: ";
    cin >> cardNumber;

    int index = findPatient(p, n, cardNumber);

    if (index == -1)
    {
        cout << "Пациент не найден!\n";
        return;
    }

    for (int i = index; i < n - 1; i++)
    {
        p[i] = p[i + 1];
    }

    n--;

    file = fopen("patients.dat", "wb");

    if (file == NULL)
    {
        cout << "Ошибка открытия файла для записи!\n";
        return;
    }

    for (int i = 0; i < n; i++)
    {
        if (fwrite(&p[i], sizeof(Patient), 1, file) != 1)
        {
            cout << "Ошибка записи в файл!\n";
            fclose(file);
            return;
        }
    }

    fclose(file);

    cout << "Пациент успешно удален!\n";
}

// Функция добавления двух пациентов в начало файла
void addPatients()
{
    FILE* file = fopen("patients.dat", "rb");

    if (file == NULL)
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    Patient p[1000];
    int n = 0;

    while (n < 998 &&
           fread(&p[n + 2], sizeof(Patient), 1, file) == 1)
    {
        n++;
    }

    if (ferror(file))
    {
        cout << "Ошибка чтения файла!\n";
        fclose(file);
        return;
    }

    fclose(file);

    Patient p1 = {};
    Patient p2 = {};

    cout << "\nВведите данные первого нового пациента:\n";

    cout << "Фамилия: ";
    cin >> p1.surname;

    cout << "Имя: ";
    cin >> p1.name;

    cout << "Отчество: ";
    cin >> p1.patronymic;

    cin.ignore(1000, '\n');

    cout << "Домашний адрес: ";
    cin.getline(p1.address, 100);

    cout << "Номер медицинской карты: ";
    cin >> p1.medicalCard;

    cout << "Номер страхового полиса: ";
    cin >> p1.insuranceNumber;

    cout << "\nВведите данные второго нового пациента:\n";

    cout << "Фамилия: ";
    cin >> p2.surname;

    cout << "Имя: ";
    cin >> p2.name;

    cout << "Отчество: ";
    cin >> p2.patronymic;

    cin.ignore(1000, '\n');

    cout << "Домашний адрес: ";
    cin.getline(p2.address, 100);

    cout << "Номер медицинской карты: ";
    cin >> p2.medicalCard;

    cout << "Номер страхового полиса: ";
    cin >> p2.insuranceNumber;

    p[0] = p1;
    p[1] = p2;

    file = fopen("patients.dat", "wb");

    if (file == NULL)
    {
        cout << "Ошибка открытия файла для записи!\n";
        return;
    }

    for (int i = 0; i < n + 2; i++)
    {
        if (fwrite(&p[i], sizeof(Patient), 1, file) != 1)
        {
            cout << "Ошибка записи в файл!\n";
            fclose(file);
            return;
        }
    }

    fclose(file);

    cout << "\nДва пациента успешно добавлены в начало файла!\n";
}

// Главная функция
int main()
{
    setlocale(LC_ALL, ".65001");

    // Формирование файла
    createFile();

    // Вывод исходного содержимого
    cout << "\nИСХОДНЫЙ ФАЙЛ:\n";
    printFile();

    // Удаление пациента
    deletePatient();

    // Вывод после удаления
    cout << "\nФАЙЛ ПОСЛЕ УДАЛЕНИЯ:\n";
    printFile();

    // Добавление двух пациентов
    addPatients();

    // Вывод итогового содержимого
    cout << "\nИТОГОВЫЙ ФАЙЛ:\n";
    printFile();

    return 0;
}
