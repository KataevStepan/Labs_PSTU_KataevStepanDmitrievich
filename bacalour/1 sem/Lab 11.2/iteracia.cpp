#include <iostream>
#include <cmath>
#include <clocale>
using namespace std;

double func(double x)
{
    return 1.0 / (3 + sin(3.6 * x));
}

int main()
{
    setlocale(LC_ALL, ".65001");
    double x = 0.85, x1, e = 0.000001;
    x1 = func(x);
    while (fabs(x1 - x) >= e)
    {
        cout << x1 << endl;
        x = x1;
        x1 = func(x);
    }
    cout << x1 << endl;
    cout << endl << "Корень: " << x1;
    return 0;
}