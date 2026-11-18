#include "microtest.hpp"

#include <cmath>

#include "..\Geometry\geometry.hpp"

using namespace we::geo;

#ifndef USED_TEST_MAIN
#define USED_TEST_MAIN
TEST_MAIN();
#endif

TEST(Vector3_Comparison) {
	ASSERT_TRUE(Vector3(1, 2, 3) == Vector3(1, 2, 3));
	ASSERT_FALSE(Vector3(0, 0, 0) == Vector3(1, 0, 0));
	
	ASSERT_TRUE(Vector3(0, 0, 0) != Vector3(0, -1, 0));
	ASSERT_FALSE(Vector3(-1, 1, -2) != Vector3(-1, 1, -2));
	
	ASSERT_TRUE(Vector3(0, 0, 0) == Vector3::ZERO);
	ASSERT_FALSE(Vector3(0, 0, 0) != Vector3::ZERO);
	
	ASSERT_TRUE(Vector3(NAN, NAN, NAN) != Vector3::INVALID);
	ASSERT_FALSE(Vector3(NAN, NAN, NAN) == Vector3::INVALID);
	
	ASSERT_TRUE(isnan(Vector3::INVALID));
	ASSERT_TRUE(isnan(Vector3(NAN, 1, 2)));
	ASSERT_TRUE(isnan(Vector3(1, NAN, 2)));
	ASSERT_TRUE(isnan(Vector3(1, 2, NAN)));
}

TEST(Vector3_BasicOps) {
	// mag & sqr_mag
	ASSERT_EQ(Vector3(-3, 4, 0).mag(), 5);
	ASSERT_EQ(Vector3(3, 0, -4).mag(), 5);
	ASSERT_EQ(Vector3(0, -3, 4).mag(), 5);
	ASSERT_EQ(Vector3(9, 12, 20).mag(), 25);
	
	ASSERT_EQ(Vector3(2, 3, 4).sqr_mag(), 29);
	
	Vector3 a;
	Vector3 b;
	
	// normalize & normalized
	a = Vector3(4, 0, 0);
	a.normalize();
	ASSERT_EQ(a, Vector3(1, 0, 0));
	
	a = Vector3(9, 12, 20);
	ASSERT_EQ(a.normalized(), Vector3(0.36, 0.48, 0.8));
		// Assert operation did not modify the operand!
		ASSERT_EQ(a, Vector3(9, 12, 20));
	
	ASSERT_EQ(Vector3(9, 12, 20).normalized(), Vector3(0.36, 0.48, 0.8));
	
	a = Vector3(1, -2, 3);
	b = Vector3(-4, -7, 10);
	
	// dot product l-value and r-value combinations.
	ASSERT_EQ(dot(a, b), 40);
	ASSERT_EQ(dot(b, a), 40);
	ASSERT_EQ(dot(Vector3(1, 2, 3), b), 12);
	ASSERT_EQ(dot(a, Vector3(-2, -3, -4)), -8);
	ASSERT_EQ(dot(Vector3(1, 2, 3), Vector3(-2, -3, -4)), -20);
		ASSERT_EQ(a, Vector3(1, -2, 3));
		ASSERT_EQ(b, Vector3(-4, -7, 10));
	
	// cross product l-value and r-value combinations.
	ASSERT_EQ(cross(a, b), Vector3(1, -22, -15));
	ASSERT_EQ(cross(b, a), Vector3(-1, 22, 15));
	ASSERT_EQ(cross(Vector3(1, 2, 3), b), Vector3(41, -22, 1));
	ASSERT_EQ(cross(a, Vector3(1, 2, 3)), Vector3(-12, 0, 4));
	ASSERT_EQ(cross(Vector3(1, 2, 3), Vector3(2, 3, 4)), Vector3(-1, 2, -1));
		ASSERT_EQ(a, Vector3(1, -2, 3));
		ASSERT_EQ(b, Vector3(-4, -7, 10));
	
	// Absolute value (l-value and r-value combinations)
	a = Vector3(1, -2, 5);
	b = Vector3(-3, 4, -6);
	ASSERT_EQ(fabs(a),                   Vector3(1, 2, 5));
	ASSERT_EQ(fabs(Vector3(1, -2, 5)),  Vector3(1, 2, 5));
	
	ASSERT_EQ(fabs(b),                   Vector3(3, 4, 6));
	ASSERT_EQ(fabs(Vector3(-3, 4, -6)), Vector3(3, 4, 6));
		ASSERT_EQ(a, Vector3(1, -2, 5));
		ASSERT_EQ(b, Vector3(-3, 4, -6));
}

TEST(Vector3_LValueArithmetic) {
	Vector3 a(1, 2, -1);
	Vector3 b(-4, -8, -12);
	
	// Negation
	ASSERT_EQ(-a, Vector3(-1, -2, 1));
		// Assert operation did not modify the operand!
		ASSERT_EQ(a, Vector3(1, 2, -1));
	
	// Standard operator arithmetic overloads.
	ASSERT_EQ(a + b, Vector3(-3, -6, -13));
		// Assert operation did not modify the operands!
		ASSERT_EQ(a, Vector3(1, 2, -1));
		ASSERT_EQ(b, Vector3(-4, -8, -12));
	
	ASSERT_EQ(a - b, Vector3(5, 10, 11));
		ASSERT_EQ(a, Vector3(1, 2, -1));
		ASSERT_EQ(b, Vector3(-4, -8, -12));
	
	ASSERT_EQ(a * b, Vector3(-4, -16, 12));
		ASSERT_EQ(a, Vector3(1, 2, -1));
		ASSERT_EQ(b, Vector3(-4, -8, -12));
	
	ASSERT_EQ(b / a, Vector3(-4, -4, 12));
		ASSERT_EQ(a, Vector3(1, 2, -1));
		ASSERT_EQ(b, Vector3(-4, -8, -12));
	
	// Combination arithmetic
	Vector3 c(0, 0, 0);
	
	c = Vector3(2, 16, 18);
	c += b;
	ASSERT_EQ(c, Vector3(-2, 8, 6));
		// Assert operation did not modify the right operand!
		ASSERT_EQ(b, Vector3(-4, -8, -12));
	
	c = Vector3(2, 16, 18);
	c -= b;
	ASSERT_EQ(c, Vector3(6, 24, 30));
		ASSERT_EQ(b, Vector3(-4, -8, -12));
	
	c = Vector3(2, 16, 18);
	c *= b;
	ASSERT_EQ(c, Vector3(-8, -128, -216));
		ASSERT_EQ(b, Vector3(-4, -8, -12));
	
	c = Vector3(2, 16, 18);
	c /= b;
	ASSERT_EQ(c, Vector3(-0.5, -2, -1.5));
		ASSERT_EQ(b, Vector3(-4, -8, -12));
	
	// Combination scalar arithmetic
	c = Vector3(4, 9, 16);
	ASSERT_EQ(c * 2, Vector3(8, 18, 32));
		ASSERT_EQ(c, Vector3(4, 9, 16));
		
	c = Vector3(4, 9, 16);
	ASSERT_EQ(2 * c, Vector3(8, 18, 32));
		ASSERT_EQ(c, Vector3(4, 9, 16));
		
	c = Vector3(4, 9, 16);
	ASSERT_EQ(c / 2, Vector3(2, 4.5, 8));
		ASSERT_EQ(c, Vector3(4, 9, 16));
		
	c = Vector3(4, 9, 16);
	ASSERT_EQ(9 / c, Vector3(2.25, 1, 0.5625));
		ASSERT_EQ(c, Vector3(4, 9, 16));
	
	c = Vector3(2, 16, 18);
	c *= -0.5;
	ASSERT_EQ(c, Vector3(-1, -8, -9));
	
	c = Vector3(2, 16, 18);
	c /= 4;
	ASSERT_EQ(c, Vector3(0.5, 4, 4.5));
}

TEST(Vector3_RValueArithmetic) {
	// Negation
	ASSERT_EQ(-Vector3(1, 2, 3), Vector3(-1, -2, -3));
	
	Vector3 a(1, 2, 3);
	Vector3 b(2, 5, 10);
	
	ASSERT_EQ(Vector3(1, 2, 3) + Vector3(2, 5, 10), Vector3(3, 7, 13));
	ASSERT_EQ(a                 + Vector3(2, 5, 10), Vector3(3, 7, 13));
	ASSERT_EQ(Vector3(1, 2, 3) + b,                  Vector3(3, 7, 13));
		ASSERT_EQ(a, Vector3(1, 2, 3));
		ASSERT_EQ(b, Vector3(2, 5, 10));
	
	ASSERT_EQ(Vector3(1, 2, 3) - Vector3(2, 5, 10), Vector3(-1, -3, -7));
	ASSERT_EQ(a                 - Vector3(2, 5, 10), Vector3(-1, -3, -7));
	ASSERT_EQ(Vector3(1, 2, 3) - b,                  Vector3(-1, -3, -7));
		ASSERT_EQ(a, Vector3(1, 2, 3));
		ASSERT_EQ(b, Vector3(2, 5, 10));
	
	ASSERT_EQ(Vector3(1, 2, 3) * Vector3(2, 5, 10), Vector3(2, 10, 30));
	ASSERT_EQ(a                 * Vector3(2, 5, 10), Vector3(2, 10, 30));
	ASSERT_EQ(Vector3(1, 2, 3) * b,                  Vector3(2, 10, 30));
		ASSERT_EQ(a, Vector3(1, 2, 3));
		ASSERT_EQ(b, Vector3(2, 5, 10));
	
	ASSERT_EQ(Vector3(1, 2, 3) / Vector3(2, 5, 10), Vector3(0.5, 0.4, 0.3));
	ASSERT_EQ(a                 / Vector3(2, 5, 10), Vector3(0.5, 0.4, 0.3));
	ASSERT_EQ(Vector3(1, 2, 3) / b,                  Vector3(0.5, 0.4, 0.3));
		ASSERT_EQ(a, Vector3(1, 2, 3));
		ASSERT_EQ(b, Vector3(2, 5, 10));
	
	ASSERT_EQ(Vector3(2, 5, 10) * 2, Vector3(4, 10, 20));
	ASSERT_EQ(2 * Vector3(2, 5, 10), Vector3(4, 10, 20));
	
	ASSERT_EQ(Vector3(2, 5, 10) / 2, Vector3(1, 2.5, 5));
	ASSERT_EQ(2 / Vector3(2, 5, 10), Vector3(1, 0.4, 0.2));
}
