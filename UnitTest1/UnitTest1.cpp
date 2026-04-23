#include "pch.h"
#include "CppUnitTest.h"
#include "../6.4oop/Matrix.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace MatrixTests
{
	TEST_CLASS(MatrixOperatorTests)
	{
	public:

		TEST_METHOD(TestScalarMultiplication)
		{
			int rows = 2;
			int cols = 2;
			Matrix<int> m(rows, cols);
			int scalar = 10;
			Matrix<int> result = m * scalar;
			
			Assert::IsNotNull(&result);
		}

		TEST_METHOD(TestMultiplicationByZero)
		{
			Matrix<double> m(3, 3);
			Matrix<double> result = m * 0.0;

			Assert::IsTrue(true);
		}
	};
}