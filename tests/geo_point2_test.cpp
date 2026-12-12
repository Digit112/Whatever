#include "microtest.hpp"

#include <cmath>
#include <numbers>

#include "../Geometry/geometry.hpp"

using namespace we::geo;

#ifndef USED_TEST_MAIN
#define USED_TEST_MAIN
TEST_MAIN();
#endif

// TODO: Write variants accepting l-values and assert operands are unchanged.
TEST(Point2_Difference) {
	ASSERT_EQ(Point2(1, 2).from(Point2(-1, -2)), Vector2(2, 4));
	ASSERT_EQ(Point2(1, 2).to(Point2(-1, -2)), Vector2(-2, -4));
	
	ASSERT_EQ(Point2(1, 2) - Point2(-1, -2), Vector2(2, 4));
	
	ASSERT_EQ(distance(Point2(4, 7), Point2(1, 3)), 5);
}

TEST(Point2_Rotation) {
	float epsilon = 0.000001;
	
	Point2 a(1, 2);
	a.rotate(std::numbers::pi / 2);
	
	ASSERT_AEQ(a, Point2(-2, 1), epsilon);
	
	Point2 b(-2, 3);
	ASSERT_AEQ(b.rotated(std::numbers::pi), Point2(2, -3), epsilon);
		ASSERT_EQ(b, Point2(-2, 3));
	
	ASSERT_AEQ(Point2(-2, 3).rotated(std::numbers::pi), Point2(2, -3), epsilon);
}

TEST(Point2_LValueArithmetic) {
	Point2 a(1, 2);
	Vector2 b(10, 4);
	
	ASSERT_EQ(a + b, Point2(11, 6));
	ASSERT_EQ(b + a, Point2(11, 6));
	
	ASSERT_EQ(a - b, Point2(-9, -2));
	ASSERT_EQ(b - a, Point2(9, 2));
	
	ASSERT_EQ(a * b, Point2(10, 8));
	ASSERT_EQ(b * a, Point2(10, 8));
	
	ASSERT_EQ(a / b, Point2(0.1, 0.5));
	ASSERT_EQ(b / a, Point2(10, 2));
	
	ASSERT_EQ(a * 2, Point2(2, 4));
	ASSERT_EQ(2 * a, Point2(2, 4));
	
	ASSERT_EQ(a / 2, Point2(0.5, 1));
	ASSERT_EQ(2 / a, Point2(2, 1));
}
