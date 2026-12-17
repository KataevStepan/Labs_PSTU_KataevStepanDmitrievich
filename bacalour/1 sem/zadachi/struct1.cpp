#include <iostream>
#include <clocale>
using namespace std;

struct Reklama
{
    double show;
    double percentOfTupe;
    double profit;
    double dohod()
    {
        return show * percentOfTupe * profit;
    }
};

int main(){
    setlocale(LC_ALL,".65001");
    Reklama s;
    cout << "Введите количество показанных объявлений: ";
    cin >> s.show;
    cout << "Введите процент постетителей, которые нажали на объявление: ";
    cin >> s.percentOfTupe;
    cout << "Введите сколько заработано в среденм от нажатия: ";
    cin >> s.profit;
    cout << "Доход: ";
    cout << s.dohod();
    return 0;
}