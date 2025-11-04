#include <iostream>
#include <iomanip>
#include <ctime>
using namespace std;

void Create(double** a, int n, double Low, double High)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = Low + (High - Low) * rand() / RAND_MAX;
}

void Print(double** a, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << setw(8) << fixed << setprecision(2) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

void PlaceMaxOnDiagonal(double** a, int n)
{
    {
        bool** used = new bool* [n];
        for (int i = 0; i < n; i++) {
            used[i] = new bool[n];
            for (int j = 0; j < n; j++)
                used[i][j] = false;
        }
        int* diag_i = new int[n];
        int* diag_j = new int[n];
        double* diag_val = new double[n];
        for (int k = 0; k < n; k++)
        {
            int max_i = 0, max_j = 0;
            double maxVal = a[0][0];
            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < n; j++)
                {
                    if (!used[i][j] && a[i][j] > maxVal)
                    {
                        maxVal = a[i][j];
                        max_i = i;
                        max_j = j;
                    }
                }
            }
            diag_i[k] = max_i;
            diag_j[k] = max_j;
            diag_val[k] = maxVal;
            used[max_i][max_j] = true;
        }
        for (int k = 0; k < n; k++)
        {
            double tmp = a[k][k];
            a[k][k] = diag_val[k];
            a[diag_i[k]][diag_j[k]] = tmp;
        }
    }
}
int FindFirstRowWithoutPositive(double** a, int n)
{
    for (int i = 0; i < n; i++)
    {
        bool hasPositive = false;
        for (int j = 0; j < n; j++)
            if (a[i][j] > 0)
            {
                hasPositive = true;
                break;
            }
        if (!hasPositive)
            return i;
    }

    return -1; 
}

int main()
{
    srand((unsigned)time(NULL));
    int n;
    cout << "n = ";
    cin >> n;
    double Low = -15.0, High = 2.0;
    double** a = new double* [n];
    for (int i = 0; i < n; i++)
        a[i] = new double[n];
    Create(a, n, Low, High);
    Print(a, n);
    int noPosRow = FindFirstRowWithoutPositive(a, n);
    PlaceMaxOnDiagonal(a, n);
    cout << "new array" << endl;
    Print(a, n);
    if (noPosRow != -1)
        cout << "first line without positive elements: " << noPosRow << endl;
    else
        cout << "there are line without positive elements." << endl;
    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}