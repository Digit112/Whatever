#include "microtest.hpp"

#include <cmath>
#include <numbers>

#include "../Geometry/geometry.hpp"

using namespace we::geo;

#ifndef USED_TEST_MAIN
#define USED_TEST_MAIN
TEST_MAIN();
#endif

TEST(Complex_Arithmetic) {
	Complex a(1, 2);
	
	ASSERT_EQ(~a, Complex(1, -2));
		ASSERT_EQ(a, Complex(1, 2));
	
	ASSERT_EQ(~Complex(1, 2), Complex(1, -2));
}

TEST(Complex_Multiplication) {
	Complex a(1, 2);
	Complex b(3, 4);
	
	// Try all combinations of l-values and r-values.
	ASSERT_EQ(a * b, Complex(-5, 10));
		// Assert operands unchanged.
		ASSERT_EQ(a, Complex(1, 2));
		ASSERT_EQ(b, Complex(3, 4));
	
	ASSERT_EQ(a             * Complex(3, 4), Complex(-5, 10));
	ASSERT_EQ(Complex(1, 2) * b,             Complex(-5, 10));
	ASSERT_EQ(Complex(1, 2) * Complex(3, 4), Complex(-5, 10));
		ASSERT_EQ(a, Complex(1, 2));
		ASSERT_EQ(b, Complex(3, 4));
}
