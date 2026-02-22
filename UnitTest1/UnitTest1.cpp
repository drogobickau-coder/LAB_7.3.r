#include "pch.h"
#include "CppUnitTest.h"
#include "../LAB_7.3.r/lab.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

void FindMax(double** a, const int n, int& maxRow, int& maxCol, int curRow, int curCol);
void RearrangeDiagonal(double** a, const int n, int diagIndex);
bool RowHasPositive(double** a, const int n, int rowNo, int colNo);
int FirstRowWithoutPositive(double** a, const int n, int rowNo);

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(FullMatrixTest)
        {
            int n = 3;

            double** a = new double* [n];
            for (int i = 0; i < n; i++)
                a[i] = new double[n];

            a[0][0] = -1; a[0][1] = -2; a[0][2] = -3;
            a[1][0] = 4;  a[1][1] = 1;  a[1][2] = -6;
            a[2][0] = 7;  a[2][1] = 8;  a[2][2] = 2;

            int maxRow = 0;
            int maxCol = 0;
            FindMax(a, n, maxRow, maxCol, 0, 0);

            Assert::AreEqual(2, maxRow);
            Assert::AreEqual(1, maxCol);

            Assert::IsFalse(RowHasPositive(a, n, 0, 0));
            Assert::IsTrue(RowHasPositive(a, n, 1, 0));

            int rowIndex = FirstRowWithoutPositive(a, n, 0);
            Assert::AreEqual(0, rowIndex);

            RearrangeDiagonal(a, n, 0);

            Assert::AreEqual(8.0, a[0][0]);

            for (int i = 0; i < n; i++)
                delete[] a[i];
            delete[] a;
        }
    };
}