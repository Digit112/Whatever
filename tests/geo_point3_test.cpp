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
TEST(Point3_Difference) {
	float epsilon = 0.000001;
	
	ASSERT_EQ(Point3(1, 2, 3).from(Point3(-1, -2, -3)), Vector3(2, 4, 6));
	ASSERT_EQ(Point3(1, 2, 3).to(Point3(-1, -2, -3)), Vector3(-2, -4, -6));
	
	ASSERT_EQ(Point3(1, 2, 3) - Point3(-1, -2, -3), Vector3(2, 4, 6));
	
	ASSERT_AEQ(distance(Point3(4, 7, 9), Point3(2, 4, 3)), 7, epsilon);
}

TEST(Point3_Rotation) {
	float epsilon = 0.000001;
	
	Point3 a(1, 2, 3);
	a.rotate(Vector3(1, 0, 0), std::numbers::pi / 2);
	ASSERT_AEQ(a, Point3(1, -3, 2), epsilon);
	
	Point3 b(1, -2, 3);
	ASSERT_AEQ(b.rotated(Vector3(0, 0, -1), std::numbers::pi * 3 / 2), Point3(2, 1, 3), epsilon);
		ASSERT_EQ(b, Point3(1, -2, 3));
	
	ASSERT_AEQ(Point3(1, -2, 3).rotated(Vector3(0, 1, 0), std::numbers::pi), Point3(-1, -2, -3), epsilon);
}

TEST(Point3_LValueArithmetic) {
	Point3 a(1, 2, 4);
	Vector3 b(10, 4, 5);
	
	ASSERT_EQ(a + b, Point3(11, 6, 9));
	ASSERT_EQ(b + a, Point3(11, 6, 9));
	
	ASSERT_EQ(a - b, Point3(-9, -2, -1));
	ASSERT_EQ(b - a, Point3(9, 2, 1));
	
	ASSERT_EQ(a * b, Point3(10, 8, 20));
	ASSERT_EQ(b * a, Point3(10, 8, 20));
	
	ASSERT_EQ(a / b, Point3(0.1, 0.5, 0.8));
	ASSERT_EQ(b / a, Point3(10, 2, 1.25));
	
	ASSERT_EQ(a * 2, Point3(2, 4, 8));
	ASSERT_EQ(2 * a, Point3(2, 4, 8));
	
	ASSERT_EQ(a / 2, Point3(0.5, 1, 2));
	ASSERT_EQ(2 / a, Point3(2, 1, 0.5));
}
