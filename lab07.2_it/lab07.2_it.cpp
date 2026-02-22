#include <iostream>
#include <iomanip>
#include <ctime>
#include <Windows.h>
using namespace std;

// Функції
void Create(int** a, const int n, const int Low, const int High);
void Print(int** a, const int n);
int** MoveRowMinsToSecondaryDiagonal(int** a, const int n);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand((unsigned)time(NULL));

    int Low = -10;
    int High = 20;
    int n;
    cout << "n = "; cin >> n;

    // Створення матриці
    int** a = new int* [n];
    for (int i = 0; i < n; i++)
        a[i] = new int[n];

    Create(a, n, Low, High);

    cout << "Початкова матриця:\n";
    Print(a, n);

    // Отримання нової матриці з мінімальними елементами на побічній діагоналі
    int** modifiedMatrix = MoveRowMinsToSecondaryDiagonal(a, n);

    cout << "Модифікована матриця:\n";
    Print(modifiedMatrix, n);

    // Звільнення пам'яті
    for (int i = 0; i < n; i++)
    {
        delete[] a[i];
        delete[] modifiedMatrix[i];
    }
    delete[] a;
    delete[] modifiedMatrix;

    return 0;
}

// Функція заповнення матриці випадковими числами
void Create(int** a, const int n, const int Low, const int High)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

// Функція виводу матриці
void Print(int** a, const int n)
{
    cout << endl;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << setw(5) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

// Функція, яка повертає нову матрицю з мінімальними елементами рядків на побічній діагоналі
int** MoveRowMinsToSecondaryDiagonal(int** a, const int n)
{
    // Створюємо нову матрицю і копіюємо дані
    int** newMatrix = new int* [n];
    for (int i = 0; i < n; i++)
    {
        newMatrix[i] = new int[n];
        for (int j = 0; j < n; j++)
            newMatrix[i][j] = a[i][j];
    }

    // Переставляємо мінімальні елементи рядків на побічну діагональ
    for (int i = 0; i < n; i++)
    {
        int minIndex = 0;
        for (int j = 1; j < n; j++)
            if (newMatrix[i][j] < newMatrix[i][minIndex])
                minIndex = j;

        int diagIndex = n - 1 - i;
        int temp = newMatrix[i][minIndex];
        newMatrix[i][minIndex] = newMatrix[i][diagIndex];
        newMatrix[i][diagIndex] = temp;
    }

    return newMatrix;
}