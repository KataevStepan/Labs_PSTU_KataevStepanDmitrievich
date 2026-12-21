#include <iostream>
#include <clocale>
using namespace std;

double func(double x)
{
    return x - (1/(3 + sin(3.6 * x)));
}

int main()
{
    setlocale(LC_ALL, ".65001");
    double a = 0, b = 0.85, z, e = 0.000001;
    z = (a + b)/2;
    while(b - a > e)
    {
        if ((func(a) * func(z)) <= 0)
            b = z;
        else
            a = z;
        cout << z << endl;
        z = (a + b)/2;
    }
    cout << endl << "корень: " << z;
}
