#include "microtest.hpp"

#include <cmath>

#include "..\Geometry\geometry.hpp"

using namespace we::geo;

#ifndef USED_TEST_MAIN
#define USED_TEST_MAIN
TEST_MAIN();
#endif

TEST(Vector2f_Comparison) {
	ASSERT_TRUE(Vector2f(1, 2) == Vector2f(1, 2));
	ASSERT_FALSE(Vector2f(0, 0) == Vector2f(1, 0));
	ASSERT_FALSE(Vector2f(0, 0) == Vector2f(0, 1));
	
	ASSERT_TRUE(Vector2f(0, 0) != Vector2f(0, -1));
	ASSERT_FALSE(Vector2f(-1, 1) != Vector2f(-1, 1));
	
	ASSERT_TRUE(Vector2f(0, 0) == Vector2f::ZERO);
	ASSERT_FALSE(Vector2f(0, 0) != Vector2f::ZERO);
	
	ASSERT_TRUE(Vector2f(NAN, NAN) != Vector2f::INVALID);
	ASSERT_FALSE(Vector2f(NAN, NAN) == Vector2f::INVALID);
	
	ASSERT_TRUE(isnan(Vector2f::INVALID));
	ASSERT_TRUE(isnan(Vector2f(NAN, 1)));
	ASSERT_TRUE(isnan(Vector2f(1, NAN)));
}

TEST(Vector2f_BasicOps) {
	// mag & sqr_mag
	ASSERT_EQ(Vector2f(3, 4).mag(), 5);
	ASSERT_EQ(Vector2f(-3, 4).mag(), 5);
	
	ASSERT_EQ(Vector2f(2, 3).sqr_mag(), 13);
	
	Vector2f a;
	Vector2f b;
	
	// normalize & normalized
	a = Vector2f(4, 0);
	a.normalize();
	ASSERT_EQ(a, Vector2f(1, 0));
	
	a = Vector2f(3, 4);
	ASSERT_EQ(a.normalized(), Vector2f(0.6, 0.8));
		// Assert operation did not modify the operand!
		ASSERT_EQ(a, Vector2f(3, 4));
	
	ASSERT_EQ(Vector2f(3, 4).normalized(), Vector2f(0.6, 0.8));
	
	a = Vector2f(1, -2);
	b = Vector2f(-4, -7);
	
	// dot product l-value and r-value combinations.
	ASSERT_EQ(dot(a, b), 10);
	ASSERT_EQ(dot(b, a), 10);
	ASSERT_EQ(dot(Vector2f(1, 2), b), -18);
	ASSERT_EQ(dot(a, Vector2f(-2, -3)), 4);
	ASSERT_EQ(dot(Vector2f(1, 2), Vector2f(-2, -3)), -8);
		ASSERT_EQ(a, Vector2f(1, -2));
		ASSERT_EQ(b, Vector2f(-4, -7));
	
	// Absolute value (l-value and r-value combinations)
	a = Vector2f(1, -2);
	b = Vector2f(-3, 4);
	ASSERT_EQ(fabs(a),               Vector2f(1, 2));
	ASSERT_EQ(fabs(Vector2f(1, -2)), Vector2f(1, 2));
	
	ASSERT_EQ(fabs(b),               Vector2f(3, 4));
	ASSERT_EQ(fabs(Vector2f(-3, 4)), Vector2f(3, 4));
		ASSERT_EQ(a, Vector2f(1, -2));
		ASSERT_EQ(b, Vector2f(-3, 4));
}

TEST(Vector2f_LValueArithmetic) {
	Vector2f a(1, 2);
	Vector2f b(-4, -6);
	
	// Negation
	ASSERT_EQ(-a, Vector2f(-1, -2));
		// Assert operation did not modify the operand!
		ASSERT_EQ(a, Vector2f(1, 2));
	
	// Standard operator arithmetic overloads.
	ASSERT_EQ(a + b, Vector2f(-3, -4));
		// Assert operation did not modify the operands!
		ASSERT_EQ(a, Vector2f(1, 2));
		ASSERT_EQ(b, Vector2f(-4, -6));
	
	ASSERT_EQ(a - b, Vector2f(5, 8));
		ASSERT_EQ(a, Vector2f(1, 2));
		ASSERT_EQ(b, Vector2f(-4, -6));
	
	ASSERT_EQ(a * b, Vector2f(-4, -12));
		ASSERT_EQ(a, Vector2f(1, 2));
		ASSERT_EQ(b, Vector2f(-4, -6));
	
	ASSERT_EQ(b / a, Vector2f(-4, -3));
		ASSERT_EQ(a, Vector2f(1, 2));
		ASSERT_EQ(b, Vector2f(-4, -6));
	
	// Combination arithmetic
	b = Vector2f(-4, -8);
	Vector2f c;
	
	c = Vector2f(2, 16);
	c += b;
	ASSERT_EQ(c, Vector2f(-2, 8));
		// Assert operation did not modify the right operand!
		ASSERT_EQ(b, Vector2f(-4, -8));
	
	c = Vector2f(2, 16);
	c -= b;
	ASSERT_EQ(c, Vector2f(6, 24));
		ASSERT_EQ(b, Vector2f(-4, -8));
	
	c = Vector2f(2, 16);
	c *= b;
	ASSERT_EQ(c, Vector2f(-8, -128));
		ASSERT_EQ(b, Vector2f(-4, -8));
	
	c = Vector2f(2, 16);
	c /= b;
	ASSERT_EQ(c, Vector2f(-0.5, -2));
		ASSERT_EQ(b, Vector2f(-4, -8));
	
	// Combination scalar arithmetic
	c = Vector2f(4, 9);
	ASSERT_EQ(c * 2, Vector2f(8, 18));
		ASSERT_EQ(c, Vector2f(4, 9));
		
	c = Vector2f(4, 9);
	ASSERT_EQ(2 * c, Vector2f(8, 18));
		ASSERT_EQ(c, Vector2f(4, 9));
		
	c = Vector2f(4, 9);
	ASSERT_EQ(c / 2, Vector2f(2, 4.5));
		ASSERT_EQ(c, Vector2f(4, 9));
		
	c = Vector2f(4, 9);
	ASSERT_EQ(9 / c, Vector2f(2.25, 1));
		ASSERT_EQ(c, Vector2f(4, 9));
	
	c = Vector2f(2, 16);
	c *= -0.5;
	ASSERT_EQ(c, Vector2f(-1, -8));
	
	c = Vector2f(2, 16);
	c /= 4;
	ASSERT_EQ(c, Vector2f(0.5, 4));
}

TEST(Vector2f_RValueArithmetic) {
	// Negation
	ASSERT_EQ(-Vector2f(1, 2), Vector2f(-1, -2));
	
	Vector2f a(1, 2);
	Vector2f b(2, 5);
	
	ASSERT_EQ(Vector2f(1, 2) + Vector2f(2, 5), Vector2f(3, 7));
	ASSERT_EQ(a              + Vector2f(2, 5), Vector2f(3, 7));
	ASSERT_EQ(Vector2f(1, 2) + b,              Vector2f(3, 7));
		ASSERT_EQ(a, Vector2f(1, 2));
		ASSERT_EQ(b, Vector2f(2, 5));
	
	ASSERT_EQ(Vector2f(1, 2) - Vector2f(2, 5), Vector2f(-1, -3));
	ASSERT_EQ(a              - Vector2f(2, 5), Vector2f(-1, -3));
	ASSERT_EQ(Vector2f(1, 2) - b,              Vector2f(-1, -3));
		ASSERT_EQ(a, Vector2f(1, 2));
		ASSERT_EQ(b, Vector2f(2, 5));
	
	ASSERT_EQ(Vector2f(1, 2) * Vector2f(2, 5), Vector2f(2, 10));
	ASSERT_EQ(a              * Vector2f(2, 5), Vector2f(2, 10));
	ASSERT_EQ(Vector2f(1, 2) * b,              Vector2f(2, 10));
		ASSERT_EQ(a, Vector2f(1, 2));
		ASSERT_EQ(b, Vector2f(2, 5));
	
	ASSERT_EQ(Vector2f(1, 2) / Vector2f(2, 5), Vector2f(0.5, 0.4));
	ASSERT_EQ(a              / Vector2f(2, 5), Vector2f(0.5, 0.4));
	ASSERT_EQ(Vector2f(1, 2) / b,              Vector2f(0.5, 0.4));
		ASSERT_EQ(a, Vector2f(1, 2));
		ASSERT_EQ(b, Vector2f(2, 5));
	
	ASSERT_EQ(Vector2f(2, 5) * 2, Vector2f(4, 10));
	ASSERT_EQ(2 * Vector2f(2, 5), Vector2f(4, 10));
	
	ASSERT_EQ(Vector2f(2, 5) / 2, Vector2f(1, 2.5));
	ASSERT_EQ(2 / Vector2f(2, 5), Vector2f(1, 0.4));
}
