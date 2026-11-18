#include "microtest.hpp"

#include <cmath>
#include <numbers>

#include "..\Geometry\geometry.hpp"

using namespace we::geo;

#ifndef USED_TEST_MAIN
#define USED_TEST_MAIN
TEST_MAIN();
#endif

// TODO: Write variants accepting l-values and assert operands are unchanged.
TEST(Point4f_Difference) {
	float epsilon = 0.00001;
	
	ASSERT_EQ(Point4f(1, 2, 3, 4).from(Point4f(-1, -2, -3, -4)), Vector4f(2, 4, 6, 8));
	ASSERT_EQ(Point4f(1, 2, 3, 4).to(Point4f(-1, -2, -3, -4)), Vector4f(-2, -4, -6, -8));
	
	ASSERT_EQ(Point4f(1, 2, 3, 4) - Point4f(-1, -2, -3, -4), Vector4f(2, 4, 6, 8));
	
	float dist = distance(Point4f(4, 7, 9, 10), Point4f(7, 12, 16, 51));
	ASSERT_AEQ(dist, 42, epsilon);
}

TEST(Point4f_LValueArithmetic) {
	Point4f a(1, 2, 4, 16);
	Vector4f b(10, 4, 5, 2);
	
	ASSERT_EQ(a + b, Point4f(11, 6, 9, 18));
	ASSERT_EQ(b + a, Point4f(11, 6, 9, 18));
	
	ASSERT_EQ(a - b, Point4f(-9, -2, -1, 14));
	ASSERT_EQ(b - a, Point4f(9, 2, 1, -14));
	
	ASSERT_EQ(a * b, Point4f(10, 8, 20, 32));
	ASSERT_EQ(b * a, Point4f(10, 8, 20, 32));
	
	ASSERT_EQ(a / b, Point4f(0.1, 0.5, 0.8, 8));
	ASSERT_EQ(b / a, Point4f(10, 2, 1.25, 0.125));
	
	ASSERT_EQ(a * 2, Point4f(2, 4, 8, 32));
	ASSERT_EQ(2 * a, Point4f(2, 4, 8, 32));
	
	ASSERT_EQ(a / 2, Point4f(0.5, 1, 2, 8));
	ASSERT_EQ(2 / a, Point4f(2, 1, 0.5, 0.125));
}