#include "pch.h"

#include "../src/basics.h"

namespace BasicsTest
{
    TEST(Factorial, Zero)
    {
        EXPECT_EQ(factorial(0), 1);
    }

    TEST(Factorial, SmallPositive)
    {
        EXPECT_EQ(factorial(1), 1);
        EXPECT_EQ(factorial(2), 2);
        EXPECT_EQ(factorial(3), 6);
        EXPECT_EQ(factorial(4), 24);
        EXPECT_EQ(factorial(5), 120);
        EXPECT_EQ(factorial(6), 720);
    }

    TEST(Factorial, LargePositive)
    {
        EXPECT_EQ(factorial(12), 479001600);
    }


    TEST(DoubleFactorial, Zero)
    {
        EXPECT_EQ(doubleFactorial(0), 1);
    }

    TEST(DoubleFactorial, SmallPositive)
    {
        EXPECT_EQ(doubleFactorial(1), 1);
        EXPECT_EQ(doubleFactorial(2), 2);
        EXPECT_EQ(doubleFactorial(3), 3);
        EXPECT_EQ(doubleFactorial(4), 8);
        EXPECT_EQ(doubleFactorial(5), 15);
        EXPECT_EQ(doubleFactorial(6), 48);
    }

    TEST(DoubleFactorial, LargePositive)
    {
        EXPECT_EQ(doubleFactorial(20), static_cast<Number>(3715891200));
    }


    TEST(IntPow, ZeroExp)
    {
        EXPECT_EQ(intPow(0, 0), 1);

        EXPECT_EQ(intPow(1, 0), 1);
        EXPECT_EQ(intPow(2, 0), 1);
        EXPECT_EQ(intPow(3, 0), 1);
    }

    TEST(IntPow, OneExp)
    {
        EXPECT_EQ(intPow(0, 1), 0);
        EXPECT_EQ(intPow(1, 1), 1);
        EXPECT_EQ(intPow(2, 1), 2);
        EXPECT_EQ(intPow(3, 1), 3);
    }

    TEST(IntPow, ZeroBase)
    {
        EXPECT_EQ(intPow(0, 1), 0);
        EXPECT_EQ(intPow(0, 2), 0);
        EXPECT_EQ(intPow(0, 3), 0);
    }

    TEST(IntPow, SmallPositive)
    {
        EXPECT_EQ(intPow(2, 2), 4);
        EXPECT_EQ(intPow(3, 3), 27);
    }
};