#pragma once

void InputRow(double** a, const int rowNo, const int n, int colNo);
void InputRows(double** a, const int n, int rowNo);
void PrintRow(double** a, const int rowNo, const int n, int colNo);
void PrintRows(double** a, const int n, int rowNo);
void FindMax(double** a, const int n, int& maxRow, int& maxCol, int curRow, int curCol);
void RearrangeDiagonal(double** a, const int n, int diagIndex);
bool RowHasPositive(double** a, const int n, int rowNo, int colNo);
int FirstRowWithoutPositive(double** a, const int n, int rowNo);