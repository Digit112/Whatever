#include "microtest.hpp"

#include <cmath>

#include "../Geometry/geometry.hpp"

using namespace we::geo;

#ifndef USED_TEST_MAIN
#define USED_TEST_MAIN
TEST_MAIN();
#endif

TEST(Projective3_Comparison) {
	ASSERT_TRUE(
		Projective3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}) ==
		Projective3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16})
	);
	ASSERT_FALSE(
		Projective3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}) !=
		Projective3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16})
	);
	
	ASSERT_TRUE(
		Projective3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 99}) !=
		Projective3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16})
	);
	ASSERT_FALSE(
		Projective3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 99}) ==
		Projective3({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16})
	);
}

TEST(Projective3_Construction) {
	Projective3 col_major({
		 1,  2,  3,  4,
		 5,  6,  7,  8,
		 9, 10, 11, 12,
		13, 14, 15, 16
	}, COL_MAJOR);
	
	Projective3 row_major({
		1, 5,  9, 13,
		2, 6, 10, 14,
		3, 7, 11, 15,
		4, 8, 12, 16
	});
	
	ASSERT_EQ(col_major, row_major);
	
	Projective3 proj(1, 3, 10, 30, -5, -25);
	
	ASSERT_AEQ(proj, Projective3({
		10,   -2,  0,   0,
		 0, -0.5,  0,  15,
		 0, -1.5, -1,   0,
		 0,    1,  0,   0
	}), 0.000001);
}

TEST(Projective3_Matrix_Ops) {
}

TEST(Projective3_Arithmetic) {
	// Addition and Subtraction
	Projective3 lhs({0, 16, 32, 48, 64, 80, 96, 112, 128, 144, 160, 176, 192, 208, 224, 240});
	Projective3 rhs({1,  2,  3,  4,  5,  6,  7,   8,   9,  10,  11,  12,  13,  14,  15,  16});
	
	ASSERT_EQ(lhs + rhs, Projective3({
		1, 18, 35, 52, 69, 86, 103, 120, 137, 154, 171, 188, 205, 222, 239, 256
	}));
	
	ASSERT_EQ(lhs - rhs, Projective3({
		-1, 14, 29, 44, 59, 74, 89, 104, 119, 134, 149, 164, 179, 194, 209, 224
	}));
	
	// Matrix Multiplication
	lhs = Projective3({
		 1, 0,  2,  6,
		 3, 4,  3,  1,
		-2, 1,  5,  4,
		 6, 3, -1, -2
	});
	
	rhs = Projective3({
		-4,  2, -6, 3,
		 1, -1,  7, 2,
		 5,  3,  2, 4,
		 1, -2,  0, 4
	});
	
	ASSERT_EQ(lhs*rhs, Projective3({
		 12, -4,  -2, 35,
		  8,  9,  16, 33,
		 38,  2,  29, 32,
		-28, 10, -17, 12
	}));
}

TEST(Projective3_Scalar_Arithmetic) {
	// l-value variants
	Projective3 proj({
		1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16
	});
	
	ASSERT_EQ(proj * 2, Projective3({
		2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32
	}));
	
	ASSERT_EQ(2 * proj, Projective3({
		2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32
	}));
	
	ASSERT_EQ(proj / 2, Projective3({
		0.5, 1, 1.5, 2, 2.5, 3, 3.5, 4, 4.5, 5, 5.5, 6, 6.5, 7, 7.5, 8
	}));
	
	ASSERT_AEQ(36 / proj, Projective3({
		36, 18, 12, 9, 7.2, 6, 36.0/7, 4.5, 4, 3.6, 36.0/11, 3, 36.0/13, 36.0/14, 2.4, 2.25
	}), 0.00001);
	
	// TODO: r-value variants + combination arithmetic
}
