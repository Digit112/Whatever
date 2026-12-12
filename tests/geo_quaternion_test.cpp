#include "microtest.hpp"

#include <cmath>
#include <numbers>

#include "../Geometry/geometry.hpp"

using namespace we::geo;

#ifndef USED_TEST_MAIN
#define USED_TEST_MAIN
TEST_MAIN();
#endif

TEST(Quaternion_Arithmetic) {
	Quaternion a(1, 2, 3, 4);
	
	ASSERT_EQ(~a, Quaternion(-1, -2, -3, 4));
		ASSERT_EQ(a, Quaternion(1, 2, 3, 4));
	
	ASSERT_EQ(~Quaternion(1, 2, 3, 4), Quaternion(-1, -2, -3, 4));
}

TEST(Quaternion_Multiplication) {
	Quaternion a(6, 3, 8, 1);
	Quaternion b(2, 7, 4, 5);
	
	ASSERT_EQ(a * b, Quaternion(-12, 14, 80, -60));
		ASSERT_EQ(a, Quaternion(6, 3, 8, 1));
		ASSERT_EQ(b, Quaternion(2, 7, 4, 5));
	
	ASSERT_EQ(a                      * Quaternion(2, 7, 4, 5), Quaternion(-12, 14, 80, -60));
	ASSERT_EQ(Quaternion(6, 3, 8, 1) * b,                      Quaternion(-12, 14, 80, -60));
	ASSERT_EQ(Quaternion(6, 3, 8, 1) * Quaternion(2, 7, 4, 5), Quaternion(-12, 14, 80, -60));
		ASSERT_EQ(a, Quaternion(6, 3, 8, 1));
		ASSERT_EQ(b, Quaternion(2, 7, 4, 5));
}
