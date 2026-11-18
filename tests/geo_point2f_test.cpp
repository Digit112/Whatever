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
TEST(Point2f_Difference) {
	ASSERT_EQ(Point2f(1, 2).from(Point2f(-1, -2)), Vector2f(2, 4));
	ASSERT_EQ(Point2f(1, 2).to(Point2f(-1, -2)), Vector2f(-2, -4));
	
	ASSERT_EQ(Point2f(1, 2) - Point2f(-1, -2), Vector2f(2, 4));
	
	ASSERT_EQ(distance(Point2f(4, 7), Point2f(1, 3)), 5);
}

TEST(Point2f_Rotation) {
	float epsilon = 0.000001;
	
	Point2f a(1, 2);
	a.rotate(std::numbers::pi / 2);
	
	ASSERT_AEQ(a, Point2f(-2, 1), epsilon);
	
	Point2f b(-2, 3);
	ASSERT_AEQ(b.rotated(std::numbers::pi), Point2f(2, -3), epsilon);
		ASSERT_EQ(b, Point2f(-2, 3));
	
	ASSERT_AEQ(Point2f(-2, 3).rotated(std::numbers::pi), Point2f(2, -3), epsilon);
}

TEST(Point2f_LValueArithmetic) {
	Point2f a(1, 2);
	Vector2f b(10, 4);
	
	ASSERT_EQ(a + b, Point2f(11, 6));
	ASSERT_EQ(b + a, Point2f(11, 6));
	
	ASSERT_EQ(a - b, Point2f(-9, -2));
	ASSERT_EQ(b - a, Point2f(9, 2));
	
	ASSERT_EQ(a * b, Point2f(10, 8));
	ASSERT_EQ(b * a, Point2f(10, 8));
	
	ASSERT_EQ(a / b, Point2f(0.1, 0.5));
	ASSERT_EQ(b / a, Point2f(10, 2));
	
	ASSERT_EQ(a * 2, Point2f(2, 4));
	ASSERT_EQ(2 * a, Point2f(2, 4));
	
	ASSERT_EQ(a / 2, Point2f(0.5, 1));
	ASSERT_EQ(2 / a, Point2f(2, 1));
}