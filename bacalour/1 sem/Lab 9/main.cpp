
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, ".65001");

    ofstream F1("F1.txt");
    if (!F1.is_open())
    {
        cout << "Ошибка создания файла F1!\n";
        return 1;
    }

    F1 << "Программирование\n";
    F1 << "Я изучаю C++\n";
    F1 << "Информатика\n";
    F1 << "Лабораторная работа\n";
    F1 << "Компьютер\n";
    F1 << "Алгоритмы\n";
    F1 << "Университет\n";
    F1 << "Студент изучает программирование\n";
    F1 << "Разработка\n";
    F1 << "Математика\n";
    F1 << "Программирование на C++\n";
    F1 << "Технологии\n";

    F1.close();
    cout << "Файл F1.txt успешно создан!\n";

    ifstream readF1("F1.txt");
    string line1;
    cout << "\nСОДЕРЖИМОЕ ФАЙЛА F1:\n";
    while (getline(readF1, line1))
    {
        cout << line1 << endl;
    }
    readF1.close();

    ifstream input("F1.txt");
    ofstream output("F2.txt");

    if (!input.is_open() || !output.is_open())
    {
        cout << "Ошибка открытия файлов!\n";
        return 1;
    }
    string line;
    int count = 0;
    while (getline(input, line))
    {
        stringstream ss(line);
        string word;
        int wordCount = 0;
        while (ss >> word)
        {
            wordCount++;
        }
        if (wordCount == 1)
        {
            output << line << endl;
            count++;
        }
    }
    input.close();
    output.close();
    cout << "\nСтроки с одним словом скопированы в F2.txt!\n";

    ifstream F2("F2.txt");

    if (!F2.is_open())
    {
        cout << "Ошибка открытия файла F2!\n";
        return 1;
    }

    string longestWord = "";
    string currentWord;

    while (F2 >> currentWord)
    {
        if (currentWord.length() > longestWord.length())
        {
            longestWord = currentWord;
        }
    }

    F2.close();

    cout << "\nРЕЗУЛЬТАТЫ\n";

    cout << "\nСамое длинное слово в F2: ";

    if (longestWord.empty())
    {
        cout << "Файл не содержит слов.\n";
    }
    else
    {
        cout << longestWord << endl;
    }

    cout << "\nСодержимое файла F2:\n";
    ifstream result("F2.txt");

    while (getline(result, line))
    {
        cout << line << endl;
    }
    result.close();

    return 0;
}
