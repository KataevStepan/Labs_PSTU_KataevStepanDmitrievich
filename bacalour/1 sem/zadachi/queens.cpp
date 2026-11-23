#include <iostream>
using namespace std;
const int size_arr = 8;
int arr[size_arr][size_arr]{};
bool f = false;
int comb = 0;

void print()
{
	for (int i = 0; i < size_arr; i++)
	{
		for (int j = 0; j < size_arr; j++)
			cout << (arr[i][j] ? "# " : "_ ");
		cout << endl;
	}
}

bool checks(int row, int col)
{
	for (int i = 0; i < row; i++)
		if (arr[i][col])
			return false;
	for (int i = 1; row - i >= 0 && col - i >= 0; i++)
		if (arr[row - i][col - i])
			return false;
	for (int i = 1; row - i >= 0 && col + i < size_arr; i++)
		if (arr[row - i][col + i])
			return false;
	return true;
}

void res(int row)
{
	if (row == size_arr)
    {
		f = true;
		cout << endl << "Result: " << endl;
		print();
		cout << endl;
		return;
	}
	if(!f)
	{
	for (int col = 0; col < size_arr; col++)
		if (checks(row, col)){
			arr[row][col] = 1;
			if(!f) 
			{
				cout << ++comb << ")" << endl;
				print();
				cout << endl;
			}
			res(row + 1);
			arr[row][col] = 0;
		}
	}
}

int main()
{
	setlocale(LC_ALL,".65001"); 
	res(0); 
	return 0;
}