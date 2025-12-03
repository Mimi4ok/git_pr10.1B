#include "pch.h"
#include "CppUnitTest.h"
#include "../gitpr10.1B/gitpr10.1B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		TEST_METHOD(SimpleTest)
		{
			StudentB arr[3] = {
				{"A", 1, CS, 5, 5, {5}},
				{"B", 1, INF, 4, 5, {5}},
				{"C", 2, MATH_ECON, 3, 4, {5}}
			};

			Assert::AreEqual(66.6667, PercentAbove45(arr, 3), 0.01);
		}
	};
}