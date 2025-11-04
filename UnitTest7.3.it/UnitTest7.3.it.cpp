#include "pch.h"
#include "CppUnitTest.h"
#include "../PR7.3.it/lab07_3_it.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest73it
{
	TEST_CLASS(UnitTest73it)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			const int n = 3;

			double data[n][n] = {
				{ 1.0, 0.0, 2.0 },
				{ -5.0, 3.0, 1.1 },
				{ -2.0, -8.0, 0.0 }
			};

			double* rows[n];
			for (int i = 0; i < n; i++)
				rows[i] = data[i];

			int result = FindFirstRowWithoutPositive(rows, n);

			Assert::AreEqual(2, result);
		}
	};
}
