#include "microtest.hpp"

#include <cmath>
#include <numbers>

#include "..\Geometry\geometry.hpp"

using namespace we::geo;

#ifndef USED_TEST_MAIN
#define USED_TEST_MAIN
TEST_MAIN();
#endif

TEST(Quaternion_Arithmetic) {
	Quaternion a(1, 2, 3, 4);
	
	ASSERT_EQ(~a, Quaternion(1, -2, -3, -4));
		ASSERT_EQ(a, Quaternion(1, 2, 3, 4));
	
	ASSERT_EQ(~Quaternion(1, 2, 3, 4), Quaternion(1, -2, -3, -4));
}

TEST(Quaternion_Multiplication) {
	Quaternion a(1, 6, 3, 8);
	Quaternion b(5, 2, 7, 4);
	
	ASSERT_EQ(a * b, Quaternion(-60, -12, 14, 80));
		ASSERT_EQ(a, Quaternion(1, 6, 3, 8));
		ASSERT_EQ(b, Quaternion(5, 2, 7, 4));
	
	ASSERT_EQ(a                      * Quaternion(5, 2, 7, 4), Quaternion(-60, -12, 14, 80));
	ASSERT_EQ(Quaternion(1, 6, 3, 8) * b,                      Quaternion(-60, -12, 14, 80));
	ASSERT_EQ(Quaternion(1, 6, 3, 8) * Quaternion(5, 2, 7, 4), Quaternion(-60, -12, 14, 80));
		ASSERT_EQ(a, Quaternion(1, 6, 3, 8));
		ASSERT_EQ(b, Quaternion(5, 2, 7, 4));
}