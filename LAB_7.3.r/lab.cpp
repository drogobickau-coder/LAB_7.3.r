#include <iostream>
#include <iomanip>
using namespace std;

void InputRow(double** a, const int rowNo, const int n, int colNo)
{
    cout << "a[" << rowNo << "][" << colNo << "] = ";
    cin >> a[rowNo][colNo];

    if (colNo < n - 1)
        InputRow(a, rowNo, n, colNo + 1);
}

void InputRows(double** a, const int n, int rowNo)
{
    InputRow(a, rowNo, n, 0);

    if (rowNo < n - 1)
        InputRows(a, n, rowNo + 1);
}

void PrintRow(double** a, const int rowNo, const int n, int colNo)
{
    cout << setw(8) << a[rowNo][colNo];

    if (colNo < n - 1)
        PrintRow(a, rowNo, n, colNo + 1);
    else
        cout << endl;
}

void PrintRows(double** a, const int n, int rowNo)
{
    PrintRow(a, rowNo, n, 0);

    if (rowNo < n - 1)
        PrintRows(a, n, rowNo + 1);
    else
        cout << endl;
}

void FindMax(double** a, const int n, int& maxRow, int& maxCol, int curRow, int curCol)
{
    if (a[curRow][curCol] > a[maxRow][maxCol])
    {
        maxRow = curRow;
        maxCol = curCol;
    }

    if (curCol < n - 1)
        FindMax(a, n, maxRow, maxCol, curRow, curCol + 1);
    else if (curRow < n - 1)
        FindMax(a, n, maxRow, maxCol, curRow + 1, 0);
}

void RearrangeDiagonal(double** a, const int n, int diagIndex)
{
    if (diagIndex >= n)
        return;

    int maxRow = diagIndex;
    int maxCol = diagIndex;

    FindMax(a, n, maxRow, maxCol, diagIndex, diagIndex);

    double temp = a[diagIndex][diagIndex];
    a[diagIndex][diagIndex] = a[maxRow][maxCol];
    a[maxRow][maxCol] = temp;

    RearrangeDiagonal(a, n, diagIndex + 1);
}

bool RowHasPositive(double** a, const int n, int rowNo, int colNo)
{
    if (a[rowNo][colNo] > 0)
        return true;

    if (colNo < n - 1)
        return RowHasPositive(a, n, rowNo, colNo + 1);
    else
        return false;
}

int FirstRowWithoutPositive(double** a, const int n, int rowNo)
{
    if (rowNo >= n)
        return -1;

    if (!RowHasPositive(a, n, rowNo, 0))
        return rowNo;

    return FirstRowWithoutPositive(a, n, rowNo + 1);
}

int main()
{
    int n;
    cout << "n = ";
    cin >> n;

    double** a = new double* [n];
    for (int i = 0; i < n; i++)
        a[i] = new double[n];

    InputRows(a, n, 0);

    cout << "\nOriginal matrix:\n";
    PrintRows(a, n, 0);

    RearrangeDiagonal(a, n, 0);

    cout << "Matrix after rearranging diagonal:\n";
    PrintRows(a, n, 0);

    int result = FirstRowWithoutPositive(a, n, 0);

    if (result != -1)
        cout << "First row without positive elements: " << result << endl;
    else
        cout << "All rows contain positive elements\n";

    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}