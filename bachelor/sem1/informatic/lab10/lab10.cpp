#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int** createArray(int n, int m)
{
    int** a = new int*[n];
    for (int i = 0; i < n; i++) a[i] = new int[m];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            a[i][j] = rand() % 100;
    return a;
}

void printArray(int** a, int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++) cout << a[i][j] << " ";
        cout << endl;
    }
}

int** deleteRowCol(int** a, int n, int m, int r, int c)
{
    int** b = new int*[n - 1];
    for (int i = 0, ni = 0; i < n; i++)
    {
        if (i == r) continue;
        b[ni] = new int[m - 1];
        for (int j = 0, nj = 0; j < m; j++)
        {
            if (j == c) continue;
            b[ni][nj++] = a[i][j];
        }
        ni++;
    }
    return b;
}

void freeArray(int** a, int n)
{
    for (int i = 0; i < n; i++) delete[] a[i];
    delete[] a;
}

int main() {
    srand(time(0));
    int n, m;
    cout << "Rows: "; cin >> n;
    cout << "Cols: "; cin >> m;

    int** a = createArray(n, m);
    cout << "\n--- Initial ---\n";
    printArray(a, n, m);

    int r, c;
    cout << "\nRow to delete (1.." << n << "): "; cin >> r;
    cout << "Col to delete (1.." << m << "): "; cin >> c;

    int** b = deleteRowCol(a, n, m, r - 1, c - 1);
    cout << "\n--- After delete ---\n";
    printArray(b, n - 1, m - 1);

    freeArray(a, n);
    freeArray(b, n - 1);
    return 0;
}