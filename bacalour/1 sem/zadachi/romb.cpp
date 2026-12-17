#include <iostream>
using namespace std;

int main()
{
    const int n = 9;
    int a[n][n];
    for(int i = 0; i < n; ++i) for(int j = 0; j < n; ++j)
        a[i][j] = 0;
    for(int i = 0; i < n; ++i)
    {
        int pr;
        if(n%2 == 0)
            pr = n/2-1;
        else
            pr = n/2;
        if(i < n/2)
        {
            a[i][pr+i] = 1;
            a[i][pr-i] = 1;
            --pr;
        }
        else if(i == n/2)
        {
            a[i][0] = 1;
            a[i][n-1] = 1;
            ++pr;
        }
        else if(i > n/2)
        {
            a[i][pr+(n-i-1)] = 1;
            a[i][pr-(n-i-1)] = 1;
            ++pr;
        }
    }
    for(int i = 0; i < n; ++i)
    {
        for(int j = 0; j < n; ++j)
            cout << a[i][j] << " ";
        cout << endl;
    }
    return 0;
}