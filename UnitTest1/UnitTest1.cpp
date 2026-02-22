#include "pch.h"
#include "CppUnitTest.h"
#include "../lab07.2_it/lab07.2_it.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			const int n = 3;

			// Створюємо тестову матрицю вручну
			int** a = new int* [n];
			a[0] = new int[n] {5, 2, 7};
			a[1] = new int[n] {9, 3, 1};
			a[2] = new int[n] {4, 8, 6};

			// Викликаємо функцію
			int** modified = MoveRowMinsToSecondaryDiagonal(a, n);

			// Перевірка мінімальних елементів на побічній діагоналі
			Assert::AreEqual(modified[0][2], 2);
			Assert::AreEqual(modified[1][1], 1);
			Assert::AreEqual(modified[2][0], 4);

			// Звільнення пам'яті
			for (int i = 0; i < n; i++) {
				delete[] a[i];
				delete[] modified[i];
			}
			delete[] a;
			delete[] modified;
		}
	};
}
