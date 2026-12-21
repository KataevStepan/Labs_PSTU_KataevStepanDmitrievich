#include <iostream>
#include <cmath>
#include <clocale>
using namespace std;

double func(double x)
{
    return x - (1.0 / (3 + sin(3.6 * x)));
}

double dfunc(double x)
{
    return 1 + (3.6 * cos(3.6 * x)) / pow(3 + sin(3.6 * x), 2);  
}

int main()
{
    setlocale(LC_ALL, ".65001");
    double x = 0, x1, e = 0.000001;
    x1 = x - func(x) / dfunc(x);
    while (abs(x1 - x) >= e)
    {
        cout << x1 << endl;

        x = x1;
        x1 = x - func(x) / dfunc(x);
    }
    cout << x1 << endl;
    cout << endl << "Корень: " << x1;
    return 0;
}