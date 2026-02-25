#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_1.2/BigInt.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
        TEST_METHOD(TestAdd)
        {
            BigInt a = makeBigInt("123");
            BigInt b = makeBigInt("456");
            BigInt sum = a.Add(b);
            Assert::AreEqual(string("579"), sum.getValue());
            Assert::IsFalse(sum.getSign());
        }

        TEST_METHOD(TestSubtract)
        {
            BigInt a = makeBigInt("123");
            BigInt b = makeBigInt("456");
            BigInt diff = a.Subtract(b);
            Assert::AreEqual(string("333"), diff.getValue());
            Assert::IsTrue(diff.getSign()); // true = negative
        }

        TEST_METHOD(TestMultiply)
        {
            BigInt a = makeBigInt("123");
            BigInt b = makeBigInt("456");
            BigInt prod = a.Multiply(b);
            Assert::AreEqual(string("56088"), prod.getValue());
            Assert::IsFalse(prod.getSign());
        }

        TEST_METHOD(TestDivide)
        {
            BigInt a = makeBigInt("56088");
            BigInt b = makeBigInt("456");
            BigInt quot = a.Divide(b);
            Assert::AreEqual(string("123"), quot.getValue());
            Assert::IsFalse(quot.getSign());
        }

        TEST_METHOD(TestCompare)
        {
            BigInt a = makeBigInt("123");
            BigInt b = makeBigInt("456");
            BigInt c = makeBigInt("123");

            Assert::AreEqual(-1, a.Compare(b)); // a < b
            Assert::AreEqual(1, b.Compare(a));  // b > a
            Assert::AreEqual(0, a.Compare(c));  // a == c
        }

        TEST_METHOD(TestNegativeNumbers)
        {
            BigInt a = makeBigInt("-123");
            BigInt b = makeBigInt("-456");

            BigInt sum = a.Add(b);
            Assert::AreEqual(string("579"), sum.getValue()); // суму беремо по модулю
            Assert::IsTrue(sum.getSign()); // negative

            BigInt diff = a.Subtract(b);
            Assert::AreEqual(string("333"), diff.getValue());
            Assert::IsTrue(diff.getSign() == false); // -123 - (-456) = 333
        }
	};
}
