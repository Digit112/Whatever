#include "microtest.hpp"

#include <cmath>

#include "..\Geometry\geometry.hpp"

using namespace we::geo;

#ifndef USED_TEST_MAIN
#define USED_TEST_MAIN
TEST_MAIN();
#endif

TEST(Vector4f_Comparison) {
	ASSERT_TRUE(Vector4f(1, 2, 3, 4) == Vector4f(1, 2, 3, 4));
	ASSERT_FALSE(Vector4f(0, 0, 0, 0) == Vector4f(1, 0, 0, 0));
	ASSERT_FALSE(Vector4f(0, 0, 0, 0) == Vector4f(0, 1, 0, 0));
	ASSERT_FALSE(Vector4f(0, 0, 0, 0) == Vector4f(0, 0, 1, 0));
	ASSERT_FALSE(Vector4f(0, 0, 0, 0) == Vector4f(0, 0, 0, 1));
	
	ASSERT_TRUE(Vector4f(0, 0, 0, 0) != Vector4f(1, 0, 0, 0));
	ASSERT_TRUE(Vector4f(0, 0, 0, 0) != Vector4f(0, 1, 0, 0));
	ASSERT_TRUE(Vector4f(0, 0, 0, 0) != Vector4f(0, 0, 1, 0));
	ASSERT_TRUE(Vector4f(0, 0, 0, 0) != Vector4f(0, 0, 0, 1));
	ASSERT_FALSE(Vector4f(-1, 1, -2, 2) != Vector4f(-1, 1, -2, 2));
	
	ASSERT_TRUE(Vector4f(0, 0, 0, 0) == Vector4f::ZERO);
	ASSERT_FALSE(Vector4f(0, 0, 0, 0) != Vector4f::ZERO);
	
	ASSERT_TRUE(Vector4f(NAN, NAN, NAN, NAN) != Vector4f::INVALID);
	ASSERT_FALSE(Vector4f(NAN, NAN, NAN, NAN) == Vector4f::INVALID);
	
	ASSERT_TRUE(isnan(Vector4f::INVALID));
	ASSERT_TRUE(isnan(Vector4f(NAN, 1, 2, 3)));
	ASSERT_TRUE(isnan(Vector4f(1, NAN, 2, 3)));
	ASSERT_TRUE(isnan(Vector4f(1, 2, NAN, 3)));
	ASSERT_TRUE(isnan(Vector4f(1, 2, 3, NAN)));
}

TEST(Vector4f_BasicOps) {
	// mag & sqr_mag
	ASSERT_EQ(Vector4f(3, 5, 7, 41).mag(), 42);
	ASSERT_EQ(Vector4f(-3, 5, -7, 41).mag(), 42);
	ASSERT_EQ(Vector4f(3, -5, 7, -41).mag(), 42);
	
	ASSERT_EQ(Vector4f(2, 3, 4, 5).sqr_mag(), 54);
	
	Vector4f a;
	Vector4f b;
	
	// normalize & normalized
	a = Vector4f(4, 0, 0, 0);
	a.normalize();
	ASSERT_EQ(a, Vector4f(1, 0, 0, 0));
	
	a = Vector4f(27, 36, 60, 100);
	ASSERT_EQ(a.normalized(), Vector4f(0.216, 0.288, 0.48, 0.8));
		// Assert operation did not modify the operand!
		ASSERT_EQ(a, Vector4f(27, 36, 60, 100));
	
	ASSERT_EQ(Vector4f(27, 36, 60, 100).normalized(), Vector4f(0.216, 0.288, 0.48, 0.8));
	
	a = Vector4f(1, -2, 3, -4);
	b = Vector4f(-4, -7, 10, -16);
	
	// dot product l-value and r-value combinations.
	ASSERT_EQ(dot(a, b), 104);
	ASSERT_EQ(dot(b, a), 104);
	ASSERT_EQ(dot(Vector4f(1, -2, 3, -4), b), 104);
	ASSERT_EQ(dot(a, Vector4f(-4, -7, 10, -16)), 104);
	ASSERT_EQ(dot(Vector4f(1, -2, 3, -4), Vector4f(-4, -7, 10, -16)), 104);
		ASSERT_EQ(a, Vector4f(1, -2, 3, -4));
		ASSERT_EQ(b, Vector4f(-4, -7, 10, -16));
	
	// Absolute value (l-value and r-value combinations)
	a = Vector4f(1, -2, 5, -7);
	b = Vector4f(-3, 4, -6, 8);
	ASSERT_EQ(fabs(a),                       Vector4f(1, 2, 5, 7));
	ASSERT_EQ(fabs(Vector4f(1, -2, 5, -7)),  Vector4f(1, 2, 5, 7));
	
	ASSERT_EQ(fabs(b),                       Vector4f(3, 4, 6, 8));
	ASSERT_EQ(fabs(Vector4f(-3, 4, -6, 8)),  Vector4f(3, 4, 6, 8));
		ASSERT_EQ(a, Vector4f(1, -2, 5, -7));
		ASSERT_EQ(b, Vector4f(-3, 4, -6, 8));
}

TEST(Vector4f_LValueArithmetic) {
	Vector4f a(1, 2, -1, -2);
	Vector4f b(-4, -8, -12, 6);
	
	// Negation
	ASSERT_EQ(-a, Vector4f(-1, -2, 1, 2));
		// Assert operation did not modify the operand!
		ASSERT_EQ(a, Vector4f(1, 2, -1, -2));
	
	// Standard operator arithmetic overloads.
	ASSERT_EQ(a + b, Vector4f(-3, -6, -13, 4));
		// Assert operation did not modify the operands!
		ASSERT_EQ(a, Vector4f(1, 2, -1, -2));
		ASSERT_EQ(b, Vector4f(-4, -8, -12, 6));
	
	ASSERT_EQ(a - b, Vector4f(5, 10, 11, -8));
		ASSERT_EQ(a, Vector4f(1, 2, -1, -2));
		ASSERT_EQ(b, Vector4f(-4, -8, -12, 6));
	
	ASSERT_EQ(a * b, Vector4f(-4, -16, 12, -12));
		ASSERT_EQ(a, Vector4f(1, 2, -1, -2));
		ASSERT_EQ(b, Vector4f(-4, -8, -12, 6));
	
	ASSERT_EQ(b / a, Vector4f(-4, -4, 12, -3));
		ASSERT_EQ(a, Vector4f(1, 2, -1, -2));
		ASSERT_EQ(b, Vector4f(-4, -8, -12, 6));
	
	// Combination arithmetic
	Vector4f c;
	b = Vector4f(-4, -8, -12, 6);
	
	c = Vector4f(2, 16, 18, 6);
	c += b;
	ASSERT_EQ(c, Vector4f(-2, 8, 6, 12));
		// Assert operation did not modify the right operand!
		ASSERT_EQ(b, Vector4f(-4, -8, -12, 6));
	
	c = Vector4f(2, 16, 18, 6);
	c -= b;
	ASSERT_EQ(c, Vector4f(6, 24, 30, 0));
		ASSERT_EQ(b, Vector4f(-4, -8, -12, 6));
	
	c = Vector4f(2, 16, 18, 6);
	c *= b;
	ASSERT_EQ(c, Vector4f(-8, -128, -216, 36));
		ASSERT_EQ(b, Vector4f(-4, -8, -12, 6));
	
	c = Vector4f(2, 16, 18, 6);
	c /= b;
	ASSERT_EQ(c, Vector4f(-0.5, -2, -1.5, 1));
		ASSERT_EQ(b, Vector4f(-4, -8, -12, 6));
	
	// Combination scalar arithmetic
	c = Vector4f(4, 9, 16, 25);
	ASSERT_EQ(c * 2, Vector4f(8, 18, 32, 50));
		ASSERT_EQ(c, Vector4f(4, 9, 16, 25));
		
	ASSERT_EQ(2 * c, Vector4f(8, 18, 32, 50));
		ASSERT_EQ(c, Vector4f(4, 9, 16, 25));
		
	ASSERT_EQ(c / 2, Vector4f(2, 4.5, 8, 12.5));
		ASSERT_EQ(c, Vector4f(4, 9, 16, 25));
		
	ASSERT_EQ(9 / c, Vector4f(2.25, 1, 0.5625, 0.36));
		ASSERT_EQ(c, Vector4f(4, 9, 16, 25));
	
	c = Vector4f(2, 16, 18, 24);
	c *= -0.5;
	ASSERT_EQ(c, Vector4f(-1, -8, -9, -12));
	
	c = Vector4f(2, 16, 18, 24);
	c /= 4;
	ASSERT_EQ(c, Vector4f(0.5, 4, 4.5, 6));
}

TEST(Vector4f_RValueArithmetic) {
	// Negation
	ASSERT_EQ(-Vector4f(1, 2, 3, 4), Vector4f(-1, -2, -3, -4));
	
	Vector4f a(1, 2, 3, 4);
	Vector4f b(2, 5, 10, 8);
	
	ASSERT_EQ(Vector4f(1, 2, 3, 4) + Vector4f(2, 5, 10, 8), Vector4f(3, 7, 13, 12));
	ASSERT_EQ(a                    + Vector4f(2, 5, 10, 8), Vector4f(3, 7, 13, 12));
	ASSERT_EQ(Vector4f(1, 2, 3, 4) + b,                     Vector4f(3, 7, 13, 12));
		ASSERT_EQ(a, Vector4f(1, 2, 3, 4));
		ASSERT_EQ(b, Vector4f(2, 5, 10, 8));
	
	ASSERT_EQ(Vector4f(1, 2, 3, 4) - Vector4f(2, 5, 10, 8), Vector4f(-1, -3, -7, -4));
	ASSERT_EQ(a                    - Vector4f(2, 5, 10, 8), Vector4f(-1, -3, -7, -4));
	ASSERT_EQ(Vector4f(1, 2, 3, 4) - b,                     Vector4f(-1, -3, -7, -4));
		ASSERT_EQ(a, Vector4f(1, 2, 3, 4));
		ASSERT_EQ(b, Vector4f(2, 5, 10, 8));
	
	ASSERT_EQ(Vector4f(1, 2, 3, 4) * Vector4f(2, 5, 10, 8), Vector4f(2, 10, 30, 32));
	ASSERT_EQ(a                    * Vector4f(2, 5, 10, 8), Vector4f(2, 10, 30, 32));
	ASSERT_EQ(Vector4f(1, 2, 3, 4) * b,                     Vector4f(2, 10, 30, 32));
		ASSERT_EQ(a, Vector4f(1, 2, 3, 4));
		ASSERT_EQ(b, Vector4f(2, 5, 10, 8));
	
	ASSERT_EQ(Vector4f(1, 2, 3, 4) / Vector4f(2, 5, 10, 8), Vector4f(0.5, 0.4, 0.3, 0.5));
	ASSERT_EQ(a                    / Vector4f(2, 5, 10, 8), Vector4f(0.5, 0.4, 0.3, 0.5));
	ASSERT_EQ(Vector4f(1, 2, 3, 4) / b,                     Vector4f(0.5, 0.4, 0.3, 0.5));
		ASSERT_EQ(a, Vector4f(1, 2, 3, 4));
		ASSERT_EQ(b, Vector4f(2, 5, 10, 8));
	
	ASSERT_EQ(Vector4f(2, 5, 10, 8) * 2, Vector4f(4, 10, 20, 16));
	ASSERT_EQ(2 * Vector4f(2, 5, 10, 8), Vector4f(4, 10, 20, 16));
	
	ASSERT_EQ(Vector4f(2, 5, 10, 8) / 2, Vector4f(1, 2.5, 5, 4));
	ASSERT_EQ(2 / Vector4f(2, 5, 10, 8), Vector4f(1, 0.4, 0.2, 0.25));
}
