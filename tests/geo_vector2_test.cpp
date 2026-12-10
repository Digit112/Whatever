#include "microtest.hpp"

#include <cmath>

#include "..\Geometry\geometry.hpp"

using namespace we::geo;

#ifndef USED_TEST_MAIN
#define USED_TEST_MAIN
TEST_MAIN();
#endif

TEST(Vector2_Comparison) {
	ASSERT_TRUE(Vector2(1, 2) == Vector2(1, 2));
	ASSERT_FALSE(Vector2(0, 0) == Vector2(1, 0));
	ASSERT_FALSE(Vector2(0, 0) == Vector2(0, 1));
	
	ASSERT_TRUE(Vector2(0, 0) != Vector2(0, -1));
	ASSERT_FALSE(Vector2(-1, 1) != Vector2(-1, 1));
	
	ASSERT_TRUE(Vector2(0, 0) == Vector2::ZERO);
	ASSERT_FALSE(Vector2(0, 0) != Vector2::ZERO);
	
	ASSERT_TRUE(Vector2(NAN, NAN) != Vector2::INVALID);
	ASSERT_FALSE(Vector2(NAN, NAN) == Vector2::INVALID);
	
	ASSERT_TRUE(isnan(Vector2::INVALID));
	ASSERT_TRUE(isnan(Vector2(NAN, 1)));
	ASSERT_TRUE(isnan(Vector2(1, NAN)));
}

TEST(Vector2_BasicOps) {
	// mag & sqr_mag
	ASSERT_EQ(Vector2(3, 4).mag(), 5);
	ASSERT_EQ(Vector2(-3, 4).mag(), 5);
	
	ASSERT_EQ(Vector2(2, 3).sqr_mag(), 13);
	
	Vector2 a;
	Vector2 b;
	
	// normalize & normalized
	a = Vector2(4, 0);
	a.normalize();
	ASSERT_EQ(a, Vector2(1, 0));
	
	a = Vector2(3, 4);
	ASSERT_EQ(a.normalized(), Vector2(0.6, 0.8));
		// Assert operation did not modify the operand!
		ASSERT_EQ(a, Vector2(3, 4));
	
	ASSERT_EQ(Vector2(3, 4).normalized(), Vector2(0.6, 0.8));
	
	a = Vector2(1, -2);
	b = Vector2(-4, -7);
	
	// dot product l-value and r-value combinations.
	ASSERT_EQ(dot(a, b), 10);
	ASSERT_EQ(dot(b, a), 10);
	ASSERT_EQ(dot(Vector2(1, 2), b), -18);
	ASSERT_EQ(dot(a, Vector2(-2, -3)), 4);
	ASSERT_EQ(dot(Vector2(1, 2), Vector2(-2, -3)), -8);
		ASSERT_EQ(a, Vector2(1, -2));
		ASSERT_EQ(b, Vector2(-4, -7));
	
	// Absolute value (l-value and r-value combinations)
	a = Vector2(1, -2);
	b = Vector2(-3, 4);
	ASSERT_EQ(fabs(a),               Vector2(1, 2));
	ASSERT_EQ(fabs(Vector2(1, -2)), Vector2(1, 2));
	
	ASSERT_EQ(fabs(b),               Vector2(3, 4));
	ASSERT_EQ(fabs(Vector2(-3, 4)), Vector2(3, 4));
		ASSERT_EQ(a, Vector2(1, -2));
		ASSERT_EQ(b, Vector2(-3, 4));
}

TEST(Vector2_LValueArithmetic) {
	Vector2 a(1, 2);
	Vector2 b(-4, -6);
	
	// Negation
	ASSERT_EQ(-a, Vector2(-1, -2));
		// Assert operation did not modify the operand!
		ASSERT_EQ(a, Vector2(1, 2));
	
	// Standard operator arithmetic overloads.
	ASSERT_EQ(a + b, Vector2(-3, -4));
		// Assert operation did not modify the operands!
		ASSERT_EQ(a, Vector2(1, 2));
		ASSERT_EQ(b, Vector2(-4, -6));
	
	ASSERT_EQ(a - b, Vector2(5, 8));
		ASSERT_EQ(a, Vector2(1, 2));
		ASSERT_EQ(b, Vector2(-4, -6));
	
	ASSERT_EQ(a * b, Vector2(-4, -12));
		ASSERT_EQ(a, Vector2(1, 2));
		ASSERT_EQ(b, Vector2(-4, -6));
	
	ASSERT_EQ(b / a, Vector2(-4, -3));
		ASSERT_EQ(a, Vector2(1, 2));
		ASSERT_EQ(b, Vector2(-4, -6));
	
	// Combination arithmetic
	b = Vector2(-4, -8);
	Vector2 c;
	
	c = Vector2(2, 16);
	c += b;
	ASSERT_EQ(c, Vector2(-2, 8));
		// Assert operation did not modify the right operand!
		ASSERT_EQ(b, Vector2(-4, -8));
	
	c = Vector2(2, 16);
	c -= b;
	ASSERT_EQ(c, Vector2(6, 24));
		ASSERT_EQ(b, Vector2(-4, -8));
	
	c = Vector2(2, 16);
	c *= b;
	ASSERT_EQ(c, Vector2(-8, -128));
		ASSERT_EQ(b, Vector2(-4, -8));
	
	c = Vector2(2, 16);
	c /= b;
	ASSERT_EQ(c, Vector2(-0.5, -2));
		ASSERT_EQ(b, Vector2(-4, -8));
	
	// Combination scalar arithmetic
	c = Vector2(4, 9);
	ASSERT_EQ(c * 2, Vector2(8, 18));
		ASSERT_EQ(c, Vector2(4, 9));
		
	c = Vector2(4, 9);
	ASSERT_EQ(2 * c, Vector2(8, 18));
		ASSERT_EQ(c, Vector2(4, 9));
		
	c = Vector2(4, 9);
	ASSERT_EQ(c / 2, Vector2(2, 4.5));
		ASSERT_EQ(c, Vector2(4, 9));
		
	c = Vector2(4, 9);
	ASSERT_EQ(9 / c, Vector2(2.25, 1));
		ASSERT_EQ(c, Vector2(4, 9));
	
	c = Vector2(2, 16);
	c *= -0.5;
	ASSERT_EQ(c, Vector2(-1, -8));
	
	c = Vector2(2, 16);
	c /= 4;
	ASSERT_EQ(c, Vector2(0.5, 4));
}

TEST(Vector2_RValueArithmetic) {
	// Negation
	ASSERT_EQ(-Vector2(1, 2), Vector2(-1, -2));
	
	Vector2 a(1, 2);
	Vector2 b(2, 5);
	
	ASSERT_EQ(Vector2(1, 2) + Vector2(2, 5), Vector2(3, 7));
	ASSERT_EQ(a              + Vector2(2, 5), Vector2(3, 7));
	ASSERT_EQ(Vector2(1, 2) + b,              Vector2(3, 7));
		ASSERT_EQ(a, Vector2(1, 2));
		ASSERT_EQ(b, Vector2(2, 5));
	
	ASSERT_EQ(Vector2(1, 2) - Vector2(2, 5), Vector2(-1, -3));
	ASSERT_EQ(a              - Vector2(2, 5), Vector2(-1, -3));
	ASSERT_EQ(Vector2(1, 2) - b,              Vector2(-1, -3));
		ASSERT_EQ(a, Vector2(1, 2));
		ASSERT_EQ(b, Vector2(2, 5));
	
	ASSERT_EQ(Vector2(1, 2) * Vector2(2, 5), Vector2(2, 10));
	ASSERT_EQ(a              * Vector2(2, 5), Vector2(2, 10));
	ASSERT_EQ(Vector2(1, 2) * b,              Vector2(2, 10));
		ASSERT_EQ(a, Vector2(1, 2));
		ASSERT_EQ(b, Vector2(2, 5));
	
	ASSERT_EQ(Vector2(1, 2) / Vector2(2, 5), Vector2(0.5, 0.4));
	ASSERT_EQ(a              / Vector2(2, 5), Vector2(0.5, 0.4));
	ASSERT_EQ(Vector2(1, 2) / b,              Vector2(0.5, 0.4));
		ASSERT_EQ(a, Vector2(1, 2));
		ASSERT_EQ(b, Vector2(2, 5));
	
	ASSERT_EQ(Vector2(2, 5) * 2, Vector2(4, 10));
	ASSERT_EQ(2 * Vector2(2, 5), Vector2(4, 10));
	
	ASSERT_EQ(Vector2(2, 5) / 2, Vector2(1, 2.5));
	ASSERT_EQ(2 / Vector2(2, 5), Vector2(1, 0.4));
}
